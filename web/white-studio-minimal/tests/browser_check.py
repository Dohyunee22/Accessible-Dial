from pathlib import Path
from playwright.sync_api import sync_playwright
root=Path(__file__).resolve().parents[1]
html=(root/'site/index.html').read_text()
import os
output=Path(os.environ.get('SCREENSHOT_DIR',str(root/'tests')))
output.mkdir(parents=True,exist_ok=True)
with sync_playwright() as p:
 b=p.chromium.launch(executable_path=os.environ.get('CHROMIUM_PATH','/usr/bin/chromium'),headless=True,args=['--no-sandbox'])
 page=b.new_page(viewport={'width':1440,'height':1050},device_scale_factor=1)
 errors=[];page.on('pageerror',lambda exc:errors.append(str(exc)))
 page.set_content(html);page.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')")
 page.screenshot(path=str(output/'AccessibleDial_White_Studio_Preview.png'),full_page=True)
 knob=page.locator('#knob');knob.focus();
 initial=page.locator('#pageIndex').inner_text(); box=knob.bounding_box(); cx=box['x']+box['width']/2; cy=box['y']+box['height']/2
 page.mouse.move(cx,cy);page.mouse.down();page.mouse.move(cx+3,cy+5);page.mouse.up();assert page.locator('#pageIndex').inner_text()==initial
 knob.dispatch_event('wheel',{'deltaY':99,'deltaMode':0});assert page.locator('#pageIndex').inner_text()==initial
 knob.dispatch_event('wheel',{'deltaY':1,'deltaMode':0});assert 'ENVIRONMENT' in page.locator('#pageIndex').inner_text()
 page.wait_for_timeout(130);knob.dispatch_event('wheel',{'deltaY':1000,'deltaMode':0});assert 'TREND' in page.locator('#pageIndex').inner_text()
 knob.dispatch_event('wheel',{'deltaY':1000,'deltaMode':0});assert 'TREND' in page.locator('#pageIndex').inner_text()
 knob.dispatch_event('keydown',{'key':'ArrowRight','repeat':True});assert 'TREND' in page.locator('#pageIndex').inner_text()
 page.wait_for_timeout(130);knob.press('ArrowLeft');page.wait_for_timeout(130);knob.press('ArrowLeft');page.wait_for_timeout(1650);assert page.locator('#phase').inner_text()=='ROTATE TO ADJUST'
 knob.press('ArrowRight');page.wait_for_timeout(350);assert page.locator('#applied').inner_text()=='76%'
 page.get_by_role('button',name='Functions').click();assert page.locator('#menus article').count()==13
 page.get_by_role('button',name='Design Gallery').click();assert page.locator('.board').evaluate('(img)=>img.complete&&img.naturalWidth>0')
 page.get_by_role('button',name='System Lab').click();page.locator('#connected').uncheck();page.get_by_role('button',name='Control',exact=True).click();assert page.locator('#linkState').inner_text()=='Lost'
 page.get_by_role('button',name='System Lab').click();page.locator('#connected').check();page.locator('#ambientEnabled').check();page.locator('#adc').fill('2900');page.get_by_role('button',name='Control',exact=True).click();assert page.locator('#linkState').inner_text()=='Ready'
 assert not errors,errors
 mobile=b.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True,device_scale_factor=1);mobile.set_content(html);mobile.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')");assert mobile.evaluate('document.documentElement.scrollWidth<=innerWidth');mobile.screenshot(path=str(output/'AccessibleDial_White_Studio_Mobile.png'),full_page=True)
 print('PASS: Chromium in-memory document initialization, center dead zone, wheel threshold/large burst, repeat suppression, keyboard rotation/dwell/ACK, function index, original gallery image, link fault/recovery, simulated ADC, mobile no horizontal overflow')
 b.close()
