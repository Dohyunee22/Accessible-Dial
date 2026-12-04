"""Check source/output separation without modifying GitHub language metadata."""
from collections import Counter
from pathlib import Path
import re
import subprocess

root = Path(subprocess.check_output(['git', 'rev-parse', '--show-toplevel'], text=True).strip())
paths = subprocess.check_output(['git', 'ls-files', '-z'], cwd=root).decode().split('\0')
paths = [x for x in paths if x]
web_roots = ('hardware-handover/web/white-studio-minimal', 'web/white-studio-minimal')
outputs = {f'{d}/site/{name}' for d in web_roots for name in ('index.html', 'core.wasm')}
errors = []
counts = Counter()
for name in paths:
    f = root / name
    if name in outputs or name.endswith('.wasm') or '/.build/' in name:
        errors.append('Tracked generated output: ' + name)
    if not f.is_file():
        continue
    counts[f.suffix.lower() or '(none)'] += f.stat().st_size
    if f.suffix.lower() in ('.html', '.htm'):
        # Long encoded data in source HTML is a review finding, not grounds
        # for deleting a potentially legitimate source file.
        if re.search(rb'(?:[A-Za-z0-9+/]{65536,}={0,2})', f.read_bytes()):
            errors.append('Large embedded payload: ' + name)
for name in sorted(outputs | {'tools/angle-input-porting/.build/core.wasm'}):
    if subprocess.run(['git', 'check-ignore', '--no-index', '-q', '--', name], cwd=root).returncode != 0:
        errors.append('Missing ignore rule: ' + name)
print('Tracked working-tree bytes by extension (not Linguist):')
for ext, size in counts.most_common(15):
    print(f'{ext:>10} {size:>12,}')
if errors:
    raise SystemExit('Source tree audit failed:\n' + '\n'.join(errors))
print('PASS: generated outputs are excluded and no large inline HTML payload found.')
