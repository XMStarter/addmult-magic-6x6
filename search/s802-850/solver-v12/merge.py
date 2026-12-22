#!/usr/bin/env python3
"""Merge the PART lines of one sum S (v12, 22.12.2026) and check that the parts cover it exactly once.

usage: merge.py S K FILE [FILE ...]      FILE: any text with PART lines (logs, RESULT lines of worker.sh)
       merge.py --compare WHOLE_FILE S K FILE [FILE ...]   also compare with the PART line of a whole run (K=1)

Checks (exit 1 on any failure):
  * every PART line of S has the same K, goals_all, gh_all and tuples (same goals, same enumeration everywhere);
  * the listed parts cover 0..K-1 exactly once (a part seen twice must have identical counters, it is used once);
  * sum of goals == goals_all and sum of gh == gh_all mod 2^64 (each goal of the sum lies in exactly one part);
  * leaves == 0 in every part.
Output: one line "MERGED S=... K=... goals=... kept=... kh=... tuples=... hit=... groups14=... g14h=... max=... calls=... nodes=...
pairs=... branch=... leaves=..." in the same field order as a whole run's PART line.
"""
import sys, re

M64 = (1 << 64) - 1
SUMF = ['goals', 'kept', 'hit', 'groups14', 'calls', 'nodes', 'pairs', 'branch', 'leaves']
HASHF = ['gh', 'kh', 'g14h']
SAME = ['goals_all', 'gh_all', 'tuples']
KEY = ['goals', 'gh', 'kept', 'kh', 'tuples', 'hit', 'groups14', 'g14h', 'max', 'calls', 'nodes', 'pairs', 'branch', 'leaves']


def parse(line):
    i = line.find('PART S=')
    if i < 0:
        return None
    d = dict(kv.split('=', 1) for kv in line[i + 5:].split() if '=' in kv)
    return d


def merge(S, K, files):
    errs = []
    lines = []
    for f in files:
        for l in open(f, errors='replace'):
            d = parse(l)
            if d and int(d['S']) == S:
                lines.append((f, d))
    if not lines:
        return None, ['no PART lines for S=%d' % S]
    ref = lines[0][1]
    byset = {}
    for f, d in lines:
        if int(d['K']) != K:
            errs.append('%s: K=%s, expected %d' % (f, d['K'], K))
            continue
        for k in SAME:
            if d[k] != ref[k]:
                errs.append('%s: %s=%s differs from %s' % (f, k, d[k], ref[k]))
        if int(d['leaves']) != 0:
            errs.append('%s: leaves=%s' % (f, d['leaves']))
        ps = tuple(int(x) for x in d['parts'].split(','))
        if ps in byset:
            if any(byset[ps][k] != d[k] for k in KEY):
                errs.append('%s: parts %s computed twice with different results' % (f, d['parts']))
            continue
        byset[ps] = d
    seen = {}
    for ps in byset:
        for k in ps:
            if k in seen:
                errs.append('part %d in two different runs: %s and %s' % (k, seen[k], ps))
            seen[k] = ps
    missing = [k for k in range(K) if k not in seen]
    if missing:
        errs.append('missing parts: %s' % ','.join(map(str, missing)))
    out = {k: 0 for k in SUMF + HASHF}
    out['max'] = 0
    for d in byset.values():
        for k in SUMF:
            out[k] += int(d[k])
        for k in HASHF:
            out[k] = (out[k] + int(d[k], 16)) & M64
        out['max'] = max(out['max'], int(d['max']))
    if out['goals'] != int(ref['goals_all']):
        errs.append('sum of goals %d != goals_all %s' % (out['goals'], ref['goals_all']))
    if out['gh'] != int(ref['gh_all'], 16):
        errs.append('sum of goal hashes %016x != gh_all %s' % (out['gh'], ref['gh_all']))
    out['tuples'] = int(ref['tuples'])
    res = 'MERGED S=%d K=%d ' % (S, K) + ' '.join(
        '%s=%s' % (k, ('%016x' % out[k]) if k in HASHF else out[k]) for k in KEY)
    return res, errs


def main(a):
    whole = None
    if a[0] == '--compare':
        whole = a[1]
        a = a[2:]
    S, K, files = int(a[0]), int(a[1]), a[2:]
    res, errs = merge(S, K, files)
    if res:
        print(res)
    if whole:
        w, e2 = merge(S, 1, [whole])
        if e2:
            errs += ['whole run: ' + x for x in e2]
        elif res:
            strip = lambda r: r.split(' ', 3)[3]
            if strip(w) == strip(res):
                print('COMPARE OK: parts == whole run')
            else:
                errs.append('parts differ from the whole run:\n  whole  ' + w + '\n  parts  ' + res)
    for e in errs:
        print('ERROR', e)
    print('MERGE OK' if not errs else 'MERGE FAIL')
    return 0 if not errs else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
