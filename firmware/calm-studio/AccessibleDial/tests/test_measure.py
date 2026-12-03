import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
from measure_mqtt import valid,matched,stats,revision_forward,completion_exit_code,matched_rejection,consistent_refresh
p=dict(value=50,duty=128,source='light',boot='abcd1234',revision=2,status='applied',seq=17,request_source='test')
assert valid(p) and matched(p,'test',17,'applied')
assert not matched(p,'other',17,'applied') and not matched(p,'test',18,'applied')
assert not valid(dict(p,value=True)) and not valid(dict(p,duty=127))
assert stats([dict(result='ACK',rtt_ms=20),dict(result='TIMEOUT',rtt_ms=None),dict(result='ACK',rtt_ms=40)])['median_ms_success_only']==30
assert stats([])['ack_rate_pct'] is None
assert not valid(dict(p,boot='zzzzzzzz')) and not valid(dict(p,boot='ABCD1234'))
assert revision_forward(0,0xffffffff) and not revision_forward(1,1) and not revision_forward(0,1) and not revision_forward(0x80000000,0)
print('PASS: measurement frame matching, invalid inputs, failed-trial exclusion from RTT, summary')

assert completion_exit_code([{}]*50,50)==0
assert completion_exit_code([{}]*49,50)==2
assert completion_exit_code([],0)==2
print("PASS: incomplete measurement exits nonzero")

error=dict(status='rejected',reason='session_mismatch',request_source='test',seq=1)
assert matched_rejection(error,'test',1)
assert not matched_rejection(error,'test',1,True)
assert not matched_rejection(dict(error,seq=True),'test',1)
assert not matched_rejection(dict(error,status='applied'),'test',1)
assert not matched_rejection(dict(error,reason=''),'test',1)
assert consistent_refresh(p,p)
assert consistent_refresh(dict(p,revision=3,value=75,duty=191),p)
assert not consistent_refresh(dict(p,value=75,duty=191),p)
assert not consistent_refresh(dict(p,boot='ffffffff'),p)
assert not consistent_refresh(dict(p,revision=1),p)
assert consistent_refresh(dict(p,revision=0),dict(p,revision=0xffffffff))
print('PASS: strict non-retained rejection matching and consistent fresh-state recovery')

sync=dict(p,status='synced',seq=18,request_source='test',applied_seq=17,applied_source='test')
assert matched(sync,'test',18,'synced') and consistent_refresh(sync,p)
assert not matched(dict(sync,applied_seq=True),'test',18,'synced')
assert not matched(dict(sync,applied_source='bad space'),'test',18,'synced')
assert not consistent_refresh(dict(sync,applied_seq=19),p)
assert not consistent_refresh(dict(sync,applied_source='another'),p)
print('PASS: sync applied-command identity and same-revision consistency')
