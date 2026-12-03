from pathlib import Path
from playwright.sync_api import sync_playwright
import os
from datetime import datetime, timezone
import json
from local_site import serve
url=serve()
root=Path(__file__).resolve().parents[1]
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=os.environ.get('CHROMIUM_PATH') or ('/usr/bin/chromium' if Path('/usr/bin/chromium').exists() else None),args=['--no-sandbox'])
 page=b.new_page(viewport={'width':1360,'height':940})
 errors=[]
 page.on('pageerror',lambda e:errors.append(str(e)))
 page.clock.install()
 page.goto(url)
 page.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')")
 # Freeze the installed clock after asynchronous WASM startup. Date.now() is
 # milliseconds; convert to an aware datetime for Playwright's pause_at.
 page.clock.pause_at(datetime.fromtimestamp((page.evaluate('Date.now()')+1000)/1000, timezone.utc))
 page.evaluate("""() => { window.__testInputs=[]; document.addEventListener('click', e => { const b=e.target.closest('button'); if(b) window.__testInputs.push({id:b.id, label:b.textContent.trim(), t:performance.now()}); }, true); }""")
 def text(n):return page.locator('#'+n).text_content()
 def snapshot():
  return page.evaluate("""() => ({t:performance.now(), page:document.querySelector('#pageIndex').textContent, heading:document.querySelector('#heading').textContent, subtitle:document.querySelector('#subtitle').textContent, requested:document.querySelector('#requested').textContent, applied:document.querySelector('#applied').textContent, link:document.querySelector('#linkState').textContent, inputs:window.__testInputs.slice(-12)})""")
 def eq(n,v):
  actual=text(n)
  assert actual==v, (n,actual,v,json.dumps(snapshot(),ensure_ascii=False))
 def wait(ms):
  start=page.evaluate('performance.now()')
  # Long waits exercise tab suspension semantics; short waits run every tick.
  if ms>=5000: page.clock.fast_forward(ms)
  else: page.clock.run_for(ms)
  assert page.evaluate('performance.now()')-start==ms, snapshot()
 def turn(n):
  for _ in range(abs(n)):
   button_id='rotateRight' if n>0 else 'rotateLeft'
   click(page.locator('#'+button_id))
   assert page.evaluate('window.__testInputs.at(-1).id')==button_id, snapshot()
   wait(160)
 def click(locator):
  start=page.evaluate('performance.now()')
  before=page.evaluate('window.__testInputs.length')
  locator.click(timeout=5000)
  assert page.evaluate('performance.now()')==start, snapshot()
  assert page.evaluate('window.__testInputs.length')==before+1, snapshot()
 def select(n):
  click(page.locator(f'[data-screen="{n}"]'))
  eq('pageIndex',{0:'Light',13:'Timer',15:'Blocks'}[n])
 def action(v):
  click(page.locator('#actions').get_by_role('button',name=v,exact=True))
  assert page.evaluate('window.__testInputs.at(-1).label')==v, snapshot()
 assert page.locator('#shortcutMode').is_checked()
 assert page.locator('#sections button').count()==16
 eq('pageIndex','Light')
 assert page.locator('#lcdBg').get_attribute('fill')=='#f3f0e7'
 select(13)
 eq('heading','TIMER')
 action('5분 시작')
 eq('subtitle','RUNNING')
 assert page.locator('[data-screen="15"]').is_disabled()
 wait(61000)
 eq('heading','TIMER')
 eq('footerText','TURN L/R TO STOP')
 turn(-1)
 eq('subtitle','STOPPED')
 saved=text('value')
 wait(5000)
 eq('value',saved)
 turn(1)
 eq('pageIndex','Stopwatch')
 action('시작 / 이어서 시작')
 wait(61000)
 eq('heading','STOPWATCH')
 eq('subtitle','RUNNING')
 turn(1)
 eq('subtitle','STOPPED')
 wait(800)
 turn(1)
 select(15)
 action('게임 시작')
 assert page.locator('#gameScreen').is_visible()
 eq('phase','BLOCKS · PLAYING')
 assert page.locator('[data-screen="0"]').is_disabled()
 before=page.locator('#gameScreen').inner_html()
 turn(1)
 assert page.locator('#gameScreen').inner_html()!=before
 turn(-1)
 wait(8200)
 eq('phase','BLOCKS · RESULT')
 wait(800)
 turn(1)
 assert not page.locator('#gameScreen').is_visible()
 # Check dispatch separately from ACK. Run all 50 ms polling callbacks, not
 # fast_forward's single callback for elapsed repeating timers.
 select(0)
 eq('pageIndex','Light')
 eq('applied','75%')
 eq('requested','75%')
 action('+ 밝기')
 eq('requested','76%')
 page.clock.run_for(350)
 eq('applied','76%')
 eq('linkState','Ready')
 click(page.locator('[data-tab="gallery"]'))
 assert page.locator('#gallery video').count()==2
 assert page.locator('#gallery .board').count()==1
 page.locator('#gallery .board').evaluate('(img) => img.decode()')
 assert page.locator('#gallery .board').evaluate('(img) => img.naturalWidth > 0')
 assert page.locator('#gallery video source').evaluate_all('els=>els.map(e=>e.getAttribute("src"))')==['assets/media/studio-groove-16x9.mp4','assets/media/studio-groove-9x16.mp4']
 assert not errors,errors
 mobile=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
 mobile.clock.install()
 mobile.goto(url)
 mobile.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')")
 mobile.clock.pause_at(datetime.fromtimestamp((mobile.evaluate('Date.now()')+1000)/1000, timezone.utc))
 assert mobile.evaluate('document.documentElement.scrollWidth<=innerWidth')
 assert mobile.locator('#rotateLeft').is_visible() and mobile.locator('#rotateRight').is_visible()
 mobile.locator('#rotateRight').tap()
 assert mobile.locator('#pageIndex').text_content()=='Timer'
 b.close()
print('PASS: Chromium default White and shortcuts, 16 sidebar pages, click/tap directions, persistent timer/stopwatch and locks, game movement and idle exit, Light ACK, three-item gallery, mobile width')
