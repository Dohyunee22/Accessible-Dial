"""Kepler-only MQTT bench: records application ACKs, not physical light output.
Run only against your own private lab broker, with other command senders paused.
"""
import argparse, csv, json, os, queue, re, secrets, statistics, time
from pathlib import Path

SET, STATE, QUERY, SYNC, AVAIL, ERROR = ('home/light/'+x for x in ('set','state','query','sync','availability','error'))

def valid(p):
    return isinstance(p,dict) and p.get('source')=='light' and type(p.get('value')) is int and 0<=p['value']<=100 and type(p.get('duty')) is int and p['duty']==(p['value']*255+50)//100 and isinstance(p.get('boot'),str) and re.fullmatch(r'[0-9a-f]{8}',p['boot']) is not None and type(p.get('revision')) is int and 0<=p['revision']<=0xffffffff

def applied_identity(p):
    if p.get('status') == 'synced':
        src, seq = p.get('applied_source'), p.get('applied_seq')
    elif p.get('status') == 'applied':
        src, seq = p.get('request_source'), p.get('seq')
    else:
        return None
    if not isinstance(src,str) or re.fullmatch(r'[A-Za-z0-9_-]{1,23}',src) is None or type(seq) is not int or not 0<=seq<=0xffffffff:
        return None
    return src,seq

def matched(p,src,seq,status):
    return valid(p) and p.get('status')==status and p.get('request_source')==src and type(p.get('seq')) is int and p['seq']==seq and applied_identity(p) is not None

def matched_rejection(p, src, seq, retained=False):
    return (not retained and isinstance(p, dict) and p.get('status') == 'rejected'
            and isinstance(p.get('reason'), str) and bool(p['reason'])
            and p.get('request_source') == src and type(p.get('seq')) is int
            and 0 <= p['seq'] <= 0xffffffff and p['seq'] == seq)

def consistent_refresh(fresh, previous):
    if not valid(fresh) or not valid(previous) or fresh['boot'] != previous['boot']:
        return False
    fresh_id, previous_id = applied_identity(fresh), applied_identity(previous)
    if fresh_id is None or previous_id is None:
        return False
    return revision_forward(fresh['revision'], previous['revision']) or (
        fresh['revision'] == previous['revision'] and fresh['value'] == previous['value'] and fresh_id == previous_id)

def revision_forward(incoming, previous):
    return 0 < ((incoming-previous)&0xffffffff) < 0x80000000

def stats(rows):
    times=sorted(r['rtt_ms'] for r in rows if r['result']=='ACK' and r['rtt_ms'] is not None)
    return {'attempts':len(rows),'ack_count':len(times),'ack_rate_pct':100*len(times)/len(rows) if rows else None,'median_ms_success_only':statistics.median(times) if times else None,'p95_ms_success_only':times[max(0, __import__('math').ceil(len(times)*.95)-1)] if times else None}

def completion_exit_code(rows, planned):
    return 0 if len(rows)==planned and planned>0 else 2

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--host',default='127.0.0.1');ap.add_argument('--port',type=int,default=1883)
    ap.add_argument('--username',default=None);ap.add_argument('--output',default='mqtt_measurements.csv')
    ap.add_argument('--mode',choices=('100','50'),default='100',help='100 RTT/ACK trials or 50 full-range ACK trials (physical output must be checked separately)')
    ap.add_argument('--timeout',type=float,default=2.5);ap.add_argument('--gap',type=float,default=0.5)
    a=ap.parse_args()
    if not (__import__("math").isfinite(a.timeout) and a.timeout>0 and __import__("math").isfinite(a.gap) and a.gap>=0):ap.error("timeout must be positive and gap nonnegative (finite)")
    import paho.mqtt.client as mqtt
    source='test_'+secrets.token_hex(6);seq=secrets.randbits(32);inbox=queue.Queue();subscribed=__import__('threading').Event()
    client=mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,client_id=source,protocol=mqtt.MQTTv311)
    if a.username:client.username_pw_set(a.username,os.environ.get('DIAL_MQTT_PASSWORD',''))
    def on_connect(c,u,flags,rc,props):
        if rc==0:c.subscribe([(STATE,1),(SYNC,1),(AVAIL,1),(ERROR,1)])
    def on_disconnect(c,u,flags,rc,props):
        inbox.put(('_transport',None,False,time.monotonic()))
    def on_subscribe(c,u,mid,rcs,props):
        if all(not x.is_failure for x in rcs):subscribed.set()
    def on_message(c,u,m):
        try:p=json.loads(m.payload)
        except (ValueError,UnicodeError):p=m.payload.decode('utf-8','replace')
        inbox.put((m.topic,p,m.retain,time.monotonic()))
    client.on_connect=on_connect;client.on_subscribe=on_subscribe;client.on_message=on_message;client.on_disconnect=on_disconnect
    def wait_for(topic,idx,status,timeout,started):
        until=time.monotonic()+timeout
        while True:
            rem=until-time.monotonic()
            if rem<=0:return None,None,'TIMEOUT'
            try:t,p,retain,at=inbox.get(timeout=rem)
            except queue.Empty:return None,None,'TIMEOUT'
            if t=='_transport':return None,None,'DISCONNECTED'
            if at<started or at>until:continue
            if t==AVAIL and p=='offline':return None,None,'OFFLINE'
            if t==ERROR and matched_rejection(p,source,idx,retain):return p,at,'REJECTED'
            if t==topic and not retain and matched(p,source,idx,status):return p,at,'ACK'
    rows=[];boot=None;client.connect(a.host,a.port,15);client.loop_start()
    try:
        if not subscribed.wait(8):raise RuntimeError('MQTT subscription not acknowledged')
        seq=(seq+1)&0xffffffff;started=time.monotonic();info=client.publish(QUERY,json.dumps({'seq':seq,'source':source}),qos=1,retain=False)
        if info.rc!=mqtt.MQTT_ERR_SUCCESS:raise RuntimeError('Initial query publish failed')
        p,_,result=wait_for(SYNC,seq,'synced',a.timeout,started)
        if result!='ACK':raise RuntimeError('Initial fresh sync failed: '+result)
        boot=p['boot'];last_verified=p;values=([round(i*100/49) for i in range(50)] if a.mode=='50' else [round(i*100/99) for i in range(100)])
        with Path(a.output).open('x',encoding='utf-8-sig',newline='') as f:
            fields=['trial','seq','requested','returned','duty','result','rtt_ms','physical_output_observation']
            writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader()
            for i,v in enumerate(values,1):
                seq=(seq+1)&0xffffffff;start=time.monotonic();info=client.publish(SET,json.dumps({'value':v,'seq':seq,'source':source,'boot':boot}),qos=1,retain=False)
                if info.rc!=mqtt.MQTT_ERR_SUCCESS:p,at,result=None,None,'PUBLISH_FAILED'
                else:p,at,result=wait_for(STATE,seq,'applied',a.timeout,start)
                if result=='ACK':
                    if p['boot']!=boot or p['value']!=v or not revision_forward(p['revision'],last_verified['revision']):result='MISMATCH'
                    else:last_verified=p
                row={'trial':i,'seq':seq,'requested':v,'returned':p.get('value') if p else None,'duty':p.get('duty') if p else None,'result':result,'rtt_ms':round((at-start)*1000,3) if at is not None and result=='ACK' else None,'physical_output_observation':''}
                writer.writerow(row);f.flush();rows.append(row);print(row)
                if result!='ACK':
                    # No automatic replay: recheck the current state before continuing.
                    if result=='DISCONNECTED':print('ABORT: transport disconnected');break
                    seq=(seq+1)&0xffffffff;started=time.monotonic();info=client.publish(QUERY,json.dumps({'seq':seq,'source':source}),qos=1,retain=False)
                    if info.rc!=mqtt.MQTT_ERR_SUCCESS:print('ABORT: fresh query publish failed');break
                    fresh,_,check=wait_for(SYNC,seq,'synced',a.timeout,started)
                    if check!='ACK' or not consistent_refresh(fresh,last_verified):print('ABORT: fresh state unavailable, inconsistent, or receiver rebooted');break
                    last_verified=fresh
                time.sleep(a.gap)
        result=stats(rows);result['planned']=len(values);result['complete']=len(rows)==len(values);result['ack_rate_pct_planned']=100*result['ack_count']/len(values);print(json.dumps(result,indent=2));print('Physical output, haptic function and sender RTT were NOT measured by this tool.')
    finally:client.disconnect();client.loop_stop()
    return completion_exit_code(rows,len(values))
if __name__=='__main__':raise SystemExit(main())
