#!/usr/bin/env python3
"""Independent tiny-graph controls for the C++ certificate verifier.
Usage: python3 test_verifier.py build/verify
"""
from itertools import combinations, permutations
from pathlib import Path
import random
import subprocess
import sys
import tempfile


def spectrum_by_orders(n, edges):
    e = {frozenset(p) for p in edges}
    mask = 0
    for k in range(3, n+1):
        found = False
        for v in combinations(range(n), k):
            for p in permutations(v[1:]):
                order = (v[0],) + p
                if all(frozenset((order[i-1], order[i])) in e for i in range(k)):
                    found = True
                    break
            if found:
                break
        if found:
            mask |= 1 << k
    return mask


def row(mask, n, edges):
    return f'{mask} {n}' + ''.join(f' {u}-{v}' for u,v in edges) + '\n'


def main():
    exe = Path(sys.argv[1]).resolve()
    rng = random.Random(84019)
    samples = []
    for n in range(3, 9):
        all_edges = list(combinations(range(n), 2))
        for p in (0.0, 0.2, 0.4, 0.6, 0.8, 1.0):
            for _ in range(4):
                edges = [e for e in all_edges if rng.random() < p]
                samples.append((n,edges))
    with tempfile.TemporaryDirectory() as temp:
        f = Path(temp) / 'case.txt'
        for n, edges in samples:
            mask = spectrum_by_orders(n, edges)
            f.write_text(row(mask,n,edges))
            ok = subprocess.run([exe,str(n),f], capture_output=True, cwd=temp)
            if ok.returncode:
                raise RuntimeError(f'correct mask rejected: {f.read_text()} {ok.stderr!r}')
            f.write_text(row(mask ^ 8,n,edges))
            no = subprocess.run([exe,str(n),f], capture_output=True, cwd=temp)
            if not no.returncode or b'incorrect spectrum' not in no.stderr:
                raise RuntimeError(f'corrupted mask not rejected: {f.read_text()}')
        for txt in ('8 3 0-0\n', '0 0\n0 0\n', '8 3 0-1 1-0\n', '0 3 0-3\n'):
            f.write_text(txt)
            invalid = subprocess.run([exe,'3',f], capture_output=True, cwd=temp)
            if not invalid.returncode:
                raise RuntimeError(f'malformed graph accepted: {txt}')
    print(f'{len(samples)} spectra independently checked by enumerating cyclic vertex orders; '
          f'{len(samples)} corrupted masks and 4 malformed certificates rejected.')


if __name__ == '__main__':
    main()
