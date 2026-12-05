from pathlib import Path
import os
from playwright.sync_api import sync_playwright
from local_site import serve
url=serve()
with sync_playwright() as p:
    browser=p.chromium.launch(executable_path=os.environ.get('CHROMIUM_PATH') or ('/usr/bin/chromium' if Path('/usr/bin/chromium').exists() else None),args=['--no-sandbox'])
    page=browser.new_page(viewport={'width':1360,'height':940})
    errors=[];page.on('pageerror',lambda e:errors.append(str(e)))
    page.goto(url);page.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')")
    original=page.locator('#applied').text_content()
    page.locator('[data-tab=bench]').click()
    assert page.locator('#bench').is_visible()
    assert page.locator('#benchMatrix .pixel').count()==72
    assert page.locator('#benchMode option').count()==15
    assert page.locator('#benchSound option').count()==29
    page.locator('#benchMode').select_option('1');assert page.locator('#benchPixelCount').text_content()=='72 / 72 logical pixels'
    page.locator('#benchMode').select_option('14');assert page.locator('#benchPixelCount').text_content()=='0 / 72 logical pixels'
    page.locator('#benchSound').select_option('10');assert '48 tones' in page.locator('#benchAudioInfo').text_content()
    page.locator('#benchPlay').click();page.wait_for_function("document.querySelector('#benchAudioStatus').textContent.includes('PLAYING')")
    page.locator('#benchMute').click();assert page.locator('#benchAudioStatus').text_content()=='STOPPED'
    page.locator('#benchShow').click();assert page.locator('#benchStop').is_enabled();page.wait_for_function("document.querySelector('#benchScene').textContent.startsWith('2/')")
    page.locator('[data-tab=control]').click();assert page.locator('#benchStop').is_disabled();assert page.locator('#applied').text_content()==original
    page.locator('[data-tab=bench]').click();assert page.locator('#benchAudioStatus').text_content()=='STOPPED'
    assert not errors,errors
    mobile=browser.new_page(viewport={'width':390,'height':844},is_mobile=True,has_touch=True)
    mobile.goto(url);mobile.wait_for_function("document.querySelector('#ready').textContent.includes('VIRTUAL ONLY')");mobile.locator('[data-tab=bench]').tap()
    assert mobile.evaluate('document.documentElement.scrollWidth<=innerWidth')
    browser.close()
print('PASS: Hardware Bench desktop/mobile, 15 modes, 29 selectors, playback start/stop, auto preview, navigation isolation and no overflow')
