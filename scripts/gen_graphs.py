#!/usr/bin/env python3
import argparse, random, sys

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--n", type=int, required=True)
    parser.add_argument("--m", type=int)
    parser.add_argument("--maxw", type=int, default=9223372036854775807)  # 2^63-1
    parser.add_argument("--minw", type=int, default=1)
    parser.add_argument("--out", type=str)
    parser.add_argument("--seed", type=int)
    parser.add_argument("--directed", action="store_true")
    parser.add_argument("--simple", action="store_true")
    args = parser.parse_args()

    if args.seed:
        random.seed(args.seed)

    n = args.n
    m = args.m if args.m else n * 4

    edges = set()
    out_edges = []

    while len(out_edges) < m:
        u = random.randint(0, n-1)
        v = random.randint(0, n-1)
        if args.simple and (u, v) in edges:
            continue
        edges.add((u, v))
        w = random.randint(args.minw, args.maxw)
        out_edges.append((u, v, w))

    f = open(args.out, "w") if args.out else sys.stdout
    f.write(f"{n} {m}\n")
    for u, v, w in out_edges:
        f.write(f"{u} {v} {w}\n")
