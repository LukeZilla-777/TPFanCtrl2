"""Report distinct MSVC/MSBuild warnings and reject growth of the known baseline."""
import argparse
from collections import Counter
from pathlib import Path
import re

BASELINE = {
    ('fancontrol.cpp', 'C28159'): 3,
    ('systemtraysdk.cpp', 'C28159'): 1,
    ('systemtraysdk.cpp', 'C4996'): 1,
}
WARNING = re.compile(r'\bwarning\s+([A-Z]+\d+)\s*:\s*(.*)', re.I)
LOCATION = re.compile(r'^(.*)\((\d+)(?:,\d+)?\)\s*:\s*$', re.I)


def collect(lines):
    result = set()
    for line in lines:
        match = WARNING.search(line)
        if not match:
            continue
        prefix = re.sub(r'^\s*\d+>\s*', '', line[:match.start()]).strip()
        location = LOCATION.match(prefix)
        if location:
            file = location[1].replace('\\', '/').rsplit('/', 1)[-1].lower()
            position = int(location[2])
        else:
            file, position = prefix.rstrip(': ').lower(), 0
        message = re.sub(r'\s+\[[^\]]+\.(?:vcxproj|proj|sln)\]\s*$', '', match[2], flags=re.I).strip()
        result.add((file, position, match[1].upper(), message))
    return result


def over_budget(diagnostics):
    counts = Counter((file, code) for file, _, code, _ in diagnostics)
    return {key: count for key, count in counts.items() if count > BASELINE.get(key, 0)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('log', type=Path)
    args = parser.parse_args()
    raw = args.log.read_bytes()
    encoding = 'utf-16' if raw.startswith((b'\xff\xfe', b'\xfe\xff')) else 'utf-8-sig'
    diagnostics = collect(raw.decode(encoding, errors='replace').splitlines())
    print(f'Distinct warnings: {len(diagnostics)}; target: 0; current ceiling: {sum(BASELINE.values())}')
    for file, line, code, message in sorted(diagnostics):
        print(f'{file}({line}): {code}: {message}')
    excess = over_budget(diagnostics)
    if excess:
        print(f'Warning regression: {excess}')
        return 1
    if diagnostics:
        print('Existing warning debt remains; zero-warning target not met.')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
