#!/usr/bin/env python3
"""Recompute both public tile lists' interfaces and test the long-even formula.

Usage: python3 check_tilings.py /path/to/supplement.zip
The supplement is linked in TILING.md. Only its two JSON files are read.
"""
from collections import Counter
from hashlib import sha256
from itertools import product
import json
from pathlib import Path
import sys
import zipfile

DIGEST = 'acb5bd18ba64ddf06989ea0eb0b4d314dad27e9864a0b53698260db29a32c355'


def require(condition, label):
    if not condition:
        raise ValueError(label)


def adjacency(n, edges):
    nbr = [set() for _ in range(n)]
    for u, v in edges:
        require(0 <= u < n and 0 <= v < n and u != v and v not in nbr[u],
                'not a finite simple graph of the stated order')
        nbr[u].add(v)
        nbr[v].add(u)
    return nbr


def path_lengths(nbr, s, t):
    result = set()
    def go(v, used, length):
        if v == t:
            result.add(length)
        else:
            for w in nbr[v]:
                if not used & (1 << w):
                    go(w, used | (1 << w), length + 1)
    go(s, 1 << s, 0)
    return result


def cycle_lengths(nbr):
    result = set()
    def go(s, v, used, order):
        if order >= 3 and s in nbr[v]:
            result.add(order)
        for w in nbr[v]:
            if w > s and not used & (1 << w):
                go(s, w, used | (1 << w), order + 1)
    for s in range(len(nbr) - 2):
        go(s, s, 1 << s, 1)
    return result


def check_colours(n, edges, continuation, terminals):
    rows = [[] for _ in range(n)]
    def add(a, b, p):
        rows[a].append((b, p))
        rows[b].append((a, p))
    e = tuple(sorted(continuation))
    require(e in {tuple(sorted(edge)) for edge in edges}, 'missing continuation edge')
    for u, v in edges:
        if tuple(sorted((u, v))) != e:
            add(u, v, 1)
    add(*e, 0)
    add(*terminals, 0)
    colour = {}
    for root in range(n):
        if root in colour:
            continue
        colour[root] = 0
        todo = [root]
        while todo:
            u = todo.pop()
            for v, p in rows[u]:
                c = colour[u] ^ p
                if v in colour:
                    require(colour[v] == c, 'parity constraint failure')
                else:
                    colour[v] = c
                    todo.append(v)


def check_catalogue(name, tiles, size):
    require(len(tiles) == size, 'catalogue length mismatch')
    for tile in tiles:
        n, r, j = (tile[key] for key in ('vertices', 'r', 'cost'))
        X, Q = (set(tile[key]) for key in ('X', 'Q'))
        label = f"{name} tile {tile['index']}"
        nbr = adjacency(n, tile['edges'])
        p, q = tile['terminals']
        require(0 <= p < n and 0 <= q < n and p != q, label + ' terminals')
        paths, cycles = path_lengths(nbr, p, q), cycle_lengths(nbr)
        require(paths == set(tile['terminal_path_lengths']), label + ' stored paths')
        require(cycles == set(tile['cycle_lengths']), label + ' stored cycles')
        require(r >= 1 and {k for k in paths if k % 2} == {2*r+1}, label + ' width')
        require({k for k in cycles if k % 2} == {2*x+1 for x in X}, label + ' X')
        require(all(1 <= x <= r for x in X), label + ' X range')
        require({r+1-k//2 for k in paths if k % 2 == 0} == Q, label + ' Q')
        require(j >= 0 and n == 2*r+2+j, label + ' cost')
        require(len(X ^ Q) <= 2*j, label + ' edit bound')
        if not tile['final_only']:
            check_colours(n, tile['edges'], tile['continuation_edge'], tile['terminals'])
    free = sorted((t['r'], tuple(t['X']), tuple(t['Q'])) for t in tiles if t['cost'] == 0)
    require(free == [(1, (), ()), (1, (1,), (1,))], 'two free choices required')
    require(all(not t['final_only'] for t in tiles if t['cost'] == 0), 'free tiles must be continuing')
    print(f'{name}: {len(tiles)} tile interfaces verified; all satisfy |X △ Q| ≤ 2j')


def assemble(seq):
    n, edges, edge = 3, {(0, 1), (1, 2), (0, 2)}, (0, 1)
    for tile in seq:
        edges.remove(edge)
        id_map = dict(zip(tile['terminals'], edge))
        for v in range(tile['vertices']):
            if v not in id_map:
                id_map[v] = n
                n += 1
        edges |= {tuple(sorted((id_map[u], id_map[v]))) for u, v in tile['edges']}
        if not tile['final_only']:
            u, v = tile['continuation_edge']
            edge = tuple(sorted((id_map[u], id_map[v])))
        else:
            edge = None
    return adjacency(n, sorted(edges))


def check_formula(tiles):
    ordinary = [t for t in tiles if t['cost'] == 0]
    others = [t for t in tiles if 0 < t['cost'] <= 2 and t['r'] <= 2]
    reps = {}
    for t in others:
        key = t['final_only'], t['cost'], t['r'], tuple(t['Q']), tuple(t['X'])
        reps.setdefault(key, t)
    # Keep short graphs cheap, but include positive costs and allow a final-only last tile.
    continuing = [t for t in reps.values() if not t['final_only']]
    final = [t for t in reps.values() if t['final_only']]
    cores = ordinary + continuing[:8]
    poollast = cores + final[:5]
    counts = Counter()
    for length in range(4):
        prefixes = product(cores, repeat=max(0, length-1))
        for prefix in prefixes:
            for tail in ([()] if not length else [(t,) for t in poollast]):
                seq = prefix + tail
                p = 0
                X, Q, expected_even = set(), set(), set()
                intervals = []
                D = 1
                for tile in reversed(seq):
                    r = tile['r']
                    X.update(p+x for x in tile['X'])
                    Q.update(p+q for q in tile['Q'])
                    intervals.append((p, r, tile['Q']))
                    ev = {k for k in tile['cycle_lengths'] if k % 2 == 0}
                    expected_even |= ev
                    D = max([D]+[r-q for q in tile['Q']]+[k//2 for k in ev])
                    p += r
                X.add(1+p)
                for offset, r, local in intervals:
                    expected_even |= {2*(y-offset-q+1) for y in X if y > offset+r for q in local}
                independent = cycle_lengths(assemble(seq))
                require(independent == ({2*y+1 for y in X} | expected_even), 'assembly identity')
                long_even = {2*(x-q+1) for x in X for q in Q if x-q > D}
                require(long_even == {k for k in independent if not k%2 and k>2*(D+1)}, 'long even identity')
                require(len(X ^ Q) <= 1+2*sum(t['cost'] for t in seq), 'total edit bound')
                counts['sequences'] += 1
                counts['using_charged'] += any(t['cost']>0 for t in seq)
                counts['using_final_only'] += any(t['final_only'] for t in seq)
    print(dict(counts), 'direct spectra agree with both identities')


def main():
    source = Path(sys.argv[1])
    require(sha256(source.read_bytes()).hexdigest() == DIGEST, 'unexpected supplement digest')
    with zipfile.ZipFile(source) as z:
        source_files = {name.replace('\\', '/').rsplit('/', 1)[-1]: name for name in z.namelist()}
        for name, size in [('catalogue158.json', 158), ('tiles.json', 1718)]:
            data = json.loads(z.read(source_files[name]))
            check_catalogue(name, data, size)
            check_formula(data)


if __name__ == '__main__':
    main()
