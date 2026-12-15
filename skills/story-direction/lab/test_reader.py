from playwright.sync_api import sync_playwright
from pathlib import Path
import sys
with sync_playwright() as pw:
 browser=pw.chromium.launch(executable_path='/usr/bin/chromium',args=['--no-sandbox'])
 for mode in ['a','b','random']:
  page=browser.new_page(viewport=dict(width=375,height=740),has_touch=True,is_mobile=True)
  page.set_default_timeout(3000)
  page.set_content(Path(sys.argv[1]).read_text().replace("location.hash.slice(1)",repr(mode)))
  assert page.locator('article').count()==1
  for j in range(3):
   for k in range(4):
    go=mode=='a' or (mode=='random' and j>k)
    page.locator('#yes' if go else '#no').click()
    page.locator('textarea').fill('<test>')
    page.locator('#next').click()
    assert page.evaluate('document.documentElement.scrollWidth')<=375
    if not go: break
  assert page.locator('details').count()==3
  assert page.locator('test').count()==0
  print(mode,page.evaluate('notes.length'))
  page.close()
 browser.close()
