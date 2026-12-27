#!/usr/bin/env python3
"""Exact experiments for the bounded-cost tiling limit (no extrapolation).
Usage: python3 tiling_limits.py /path/to/Botsford-november-supplement.zip
"""
from collections import defaultdict
from fractions import Fraction
from hashlib import sha256
import json
from pathlib import Path
import sys
import zipfile

DIGEST = 'acb5bd18ba64ddf06989ea0eb0b4d314dad27e9864a0b53698260db29a32c355'


def load(path, filename, J):
    f = Path(path)
    if sha256(f.read_bytes()).hexdigest() != DIGEST:
        raise ValueError('unrecognized November 2026 supplement')
    with zipfile.ZipFile(f) as z:
        member, = (p for p in z.namelist() if p.replace('\\', '/').endswith('/'+filename))
        return [t for t in json.loads(z.read(member)) if t['cost'] <= J]


def parameters(tiles):
    B = max([0] + [-q for t in tiles for q in t['Q']])
    D = max([1] + [t['r']-q for t in tiles for q in t['Q']] +
            [k//2 for t in tiles for k in t['cycle_lengths'] if k%2 == 0])
    R = max(t['r'] for t in tiles)
    return B, D, R


def boundary_average(tiles, J, L):
    """Average # attainable high patterns over independent left/right odd fringes."""
    B, D, R = parameters(tiles)
    K, H = L+B, L+B-1+R
    cap = (1<<K)-1
    q_by_left = defaultdict(set)
    nodes = set()

    def prefixes(p, j, odd, lowq):
        node = p,j,odd,lowq
        if node in nodes:
            return
        nodes.add(node)
        if p >= K:
            for tail in range(1<<(H-p)):
                q_by_left[odd|(tail<<p)].add(lowq)
            return
        for t in tiles:
            if j+t['cost'] > J or (t['final_only'] and p):
                continue
            x = sum(1<<(p+a-1) for a in t['X'])
            q = sum(1<<(p+b+B) for b in t['Q'] if p+b<L)
            prefixes(p+t['r'], j+t['cost'], odd|x, lowq|q)

    prefixes(0,0,0,0)
    assert len(q_by_left)==1<<H
    total=0
    for opts in q_by_left.values():
        for right in range(1<<(K-1)):
            u=(right<<1)|1
            patterns=set()
            for q in opts:
                v=u
                x=0
                while v:
                    bit=v&-v
                    v^=bit
                    x |= q<<(bit.bit_length()-1)
                patterns.add(x & cap)
            total+=len(patterns)
    return Fraction(total,1<<(H+K-1)), max(H+K,L+D),len(nodes)


def direct(tiles,J,M):
    """Transfer the entire odd/even spectrum, retaining least cost per state."""
    cont=[{} for _ in range(M+1)]
    final=[{} for _ in range(M+1)]
    cont[1][(2,0)]=0
    pre=[(t['r'],t['cost'],t['final_only'],sum(1<<x for x in t['X']),
          sum(1<<(k//2) for k in t['cycle_lengths'] if k%2==0),
          tuple(t['r']+1-q for q in t['Q'])) for t in tiles]
    for m in range(1,M+1):
        for (y,e),j in cont[m].items():
            for r,c,last,x,local,shift in pre:
                if m+r>M or j+c>J:
                    continue
                even=e|local
                for d in shift:
                    even |= y<<d
                dest=final if last else cont
                record=(y<<r)|x,even
                if j+c < dest[m+r].get(record,J+1):
                    dest[m+r][record]=j+c
    return [set(cont[m])|set(final[m]) for m in range(M+1)]


def exact_projection(family, m, L):
    q=defaultdict(set)
    for y,e in family:
        q[y].add(e>>(m-L+2))
    return Fraction(sum(map(len,q.values())),1<<(m-1))


def main():
    for name in ('catalogue158.json','tiles.json'):
        for J in [0,1,2]:
            ts=load(sys.argv[1],name,J)
            experiments={L:boundary_average(ts,J,L) for L in range(1,5)}
            threshold=max(item[1] for L,item in experiments.items() if L<=2)
            families=direct(ts,J,threshold+1)
            for L,(mu,cut,nodes) in experiments.items():
                print(f'{name}: J={J} L={L}: mean={mu} ({float(mu):.8f}), m>={cut}, {nodes} states')
                if L<=2:
                    for m in range(cut,threshold+2):
                        assert exact_projection(families[m],m,L)==mu,(name,J,L,m)
            print('  direct projected counts agree; full exact normalized counts at the largest two test widths:',
                  [(m, str(Fraction(len(families[m]),1<<(m-1)))) for m in [threshold,threshold+1]])


if __name__=='__main__':
    main()
