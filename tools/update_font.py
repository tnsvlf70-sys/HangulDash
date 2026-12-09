"""Optional development helper: python tools/update_font.py FULL_KOREAN_FONT.otf [--font-number 1]."""
import argparse
import json
import re
from pathlib import Path
from fontTools import subset
from fontTools.ttLib import TTFont

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('font', help='Original Korean font, for example Noto Sans CJK KR Bold')
parser.add_argument('--font-number', type=int, default=0, help='Face index for TTC collections')
args = parser.parse_args()
root = Path(__file__).resolve().parents[1]
texts = (root / 'src/translations.inc').read_text(encoding='utf-8') + (root / 'src/main.cpp').read_text(encoding='utf-8')
chars = set(range(32, 127)) | {8226} | {ord(c) for c in texts if ord(c) > 127}
font = TTFont(args.font, fontNumber=args.font_number)
missing = chars - set(font.getBestCmap())
if missing:
    raise SystemExit('Missing glyphs: ' + ''.join(map(chr, sorted(missing))))
options = subset.Options()
options.name_IDs = ['*']
options.name_legacy = True
options.name_languages = ['*']
subsetter = subset.Subsetter(options=options)
subsetter.populate(unicodes=chars)
subsetter.subset(font)
font.save(root / 'resources/Hangul.otf')
manifest_path = root / 'mod.json'
manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
manifest['resources']['fonts']['Hangul']['charset'] = '32-126,' + ','.join(map(str, sorted(chars - set(range(32, 127)))))
manifest_path.write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
print(f'Generated {len(chars)} glyphs.')
