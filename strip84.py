#!/usr/bin/env python3
"""Exhaustively check the width-two strip reduction up to --levels (default 4)."""
import argparse


def graph_edges(m):
    return [(2*i, 2*i+1) for i in range(m)] + [
        (2*i+x, 2*i+2+y) for i in range(m-1) for x in (0, 1) for y in (0, 1)
    ]


def direct(m, edges, mask):
    neighbors = [0] * (2*m)
    for i, (v, w) in enumerate(edges):
        if mask >> i & 1:
            neighbors[v] |= 1 << w
            neighbors[w] |= 1 << v
    lengths = 0
    for start in range(2*m):
        root = 1 << start
        higher = -2 * root
        def walk(v, seen, k):
            nonlocal lengths
            if k >= 3 and neighbors[v] & root:
                lengths |= 1 << k
            next_bits = neighbors[v] & higher & ~seen
            while next_bits:
                w = next_bits & -next_bits
                next_bits ^= w
                walk(w.bit_length() - 1, seen | w, k+1)
        walk(start, root, 1)
    return lengths


def model(m, mask):
    lengths, marks, lo, vertices = 0, [], 0, 1
    def close(hi):
        nonlocal lengths, vertices
        vertices += hi - lo + 1
        for i, x in enumerate(marks):
            for y in marks[i+1:]:
                lengths |= 1 << (y-x+2)
        marks.clear()
    for i in range(m):
        rung_pos = 2*i
        if mask >> i & 1:
            marks.append(rung_pos)
        if i == m-1:
            close(rung_pos)
            break
        inter = (mask >> (m+4*i)) & 15
        matched = inter & 9 == 9 or inter & 6 == 6
        if inter == 15:
            lengths |= 1 << 4
        if matched:
            if inter.bit_count() >= 3:
                marks.append(rung_pos+1)
        else:
            fork_left = inter in (3, 12)
            fork_right = inter in (5, 10)
            if fork_right:
                marks.append(rung_pos+1)
            close(rung_pos + int(fork_right))
            lo = rung_pos+2 - int(fork_left)
            if fork_left:
                marks.append(lo)
    return lengths, vertices


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--levels', type=int, default=4)
    ns = p.parse_args()
    for m in range(1, ns.levels+1):
        edges = graph_edges(m)
        spectra = set()
        for mask in range(1 << len(edges)):
            x = direct(m, edges, mask)
            y, n = model(m, mask)
            assert x == y and n <= 2*m, (m, mask, x, y, n)
            spectra.add(x)
        print(f'm={m}: {1 << len(edges):,} labeled strips, {len(spectra):,} spectra; all match')


if __name__ == '__main__':
    main()
