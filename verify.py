#!/usr/bin/env python3
"""Independent verifier for the Erdos #89 diameter<=7 lattice table.

Checks, from examples.json and first principles only:
 1. the 20 squared triangular-lattice distances <= 49;
 2. sharpness examples: size, distinct squared distances <= m,
    diameter squared <= 49 (exact integer arithmetic);
 3. palette counts C(20,m);
 4. negative controls (mutated example / wrong table must be rejected);
 5. an independent Python bitset MCQ re-run of the palette sweep for
    m = 13..20 (all palettes), asserting no clique of size record+1.
    (The C program sweep.c covers m = 10..20; see results.log.
     Pass --full to also re-run m = 10..12 in Python, which is slow.)
"""
import itertools, json, math, sys, time

RECORDS = {10:24, 11:27, 12:27, 13:31, 14:34, 15:37, 16:37,
           17:42, 18:45, 19:48, 20:49}
VALS = [1,3,4,7,9,12,13,16,19,21,25,27,28,31,36,37,39,43,48,49]

def d2(p, q):
    da, db = p[0]-q[0], p[1]-q[1]
    return da*da + da*db + db*db

def check_example(m, ex):
    pts = [tuple(p) for p in ex["points"]]
    assert len(pts) == ex["size"] == RECORDS[m], (m, len(pts))
    assert len(set(pts)) == len(pts), "duplicate points"
    ds = sorted({d2(p, q) for i, p in enumerate(pts) for q in pts[i+1:]})
    assert ds == ex["squared_distances"], (m, ds)
    assert len(ds) <= m, (m, ds)
    assert max(ds) == ex["diameter_squared"] <= 49, (m, ds)
    return ds

# Global point set: all lattice points with norm^2 in VALS, plus origin.
POINTS = [(0, 0)] + [(a, b) for a in range(-8, 9) for b in range(-8, 9)
                      if a*a + a*b + b*b in set(VALS)]
IDX = {p: i for i, p in enumerate(POINTS)}
# NEIGH[v][i] = bitmask of global points at squared distance v from POINTS[i]
NEIGH = {v: [0]*len(POINTS) for v in VALS}
for i, p in enumerate(POINTS):
    for j, q in enumerate(POINTS):
        if i != j and d2(p, q) in NEIGH:
            NEIGH[d2(p, q)][i] |= 1 << j
POOL_BY_VAL = {v: [IDX[p] for p in POINTS if d2(p, (0, 0)) == v] for v in VALS}

def has_clique(palette, target):
    pool = [0] + [i for v in palette for i in POOL_BY_VAL[v]]
    adj = {}
    for i in pool:
        mask = 0
        for v in palette:
            mask |= NEIGH[v][i]
        adj[i] = mask
    cand = sorted(pool[1:], key=lambda i: -bin(adj[i]).count("1"))
    best = [target - 1]

    def color_sort(cands):
        order, remaining, c = [], cands[:], 0
        while remaining:
            c += 1
            chosen_mask, nxt = 0, []
            for u in remaining:
                if adj[u] & chosen_mask == 0:
                    chosen_mask |= 1 << u
                    order.append((u, c))
                else:
                    nxt.append(u)
            remaining = nxt
        return order

    def expand(rsize, ordered):
        for i in range(len(ordered) - 1, -1, -1):
            v, col = ordered[i]
            if rsize + col <= best[0]:
                return
            nc = [u for u, _ in ordered[:i] if (adj[v] >> u) & 1]
            if not nc:
                if rsize + 1 > best[0]:
                    best[0] = rsize + 1
            else:
                expand(rsize + 1, color_sort(nc))
            if best[0] >= target:
                return

    expand(1, color_sort(cand))
    return best[0] >= target

def main():
    full = "--full" in sys.argv
    vals = sorted({a*a+a*b+b*b for a in range(-15, 16)
                   for b in range(-15, 16)} - {0})
    assert vals[:20] == VALS and vals[20] == 52, vals[:21]
    print("lattice values <=49:", VALS)
    examples = json.load(open("examples.json"))
    for m in sorted(RECORDS):
        ds = check_example(m, examples[str(m)])
        print(f"example m={m} size={RECORDS[m]} distances={len(ds)} "
              f"diameter2={max(ds)} OK")
    # negative controls
    bad = json.loads(json.dumps(examples["12"]))
    bad["points"][0] = [30, 30]
    try:
        check_example(12, bad); raise SystemExit("negative control FAILED")
    except AssertionError:
        print("negative control (moved point) correctly rejected")
    bad2 = json.loads(json.dumps(examples["12"])); bad2["size"] = 28
    try:
        check_example(12, bad2); raise SystemExit("negative control FAILED")
    except AssertionError:
        print("negative control (wrong size) correctly rejected")
    assert not has_clique(VALS[:12], 28), "control: 28-clique in first12?"
    assert has_clique(VALS[:12], 27), "control: 27-clique in first12 missing"
    print("negative/positive clique controls OK")
    ms = range(10, 21) if full else range(13, 21)
    for m in ms:
        target = RECORDS[m] + 1
        t0 = time.time(); cnt = 0
        for palette in itertools.combinations(VALS, m):
            cnt += 1
            assert not has_clique(palette, target), (m, palette)
        assert cnt == math.comb(20, m), (m, cnt)
        print(f"python sweep m={m} target={target} palettes={cnt} "
              f"found=0 time={time.time()-t0:.1f}s", flush=True)
    print("PASS")

if __name__ == "__main__":
    main()
