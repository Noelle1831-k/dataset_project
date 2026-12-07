"""Deterministic ranking and weighted-interval itinerary planning."""

from analytics import value_of


def metric_of(leg, key):
    if key == "cost":
        return leg["cost"]
    if key == "dist":
        return leg["dist"]
    if key == "dur":
        return leg["end"] - leg["start"]
    return value_of(leg)


def rank_routes(store, k, key):
    rows = []
    for rid in store.sorted_ids():
        rows.append((metric_of(store.get(rid), key), rid))
    rows.sort(key=lambda pair: (-pair[0], pair[1]))
    if len(rows) > k:
        rows = rows[:k]
    lines = ["RANK %d" % len(rows)]
    for pos, pair in enumerate(rows):
        lines.append("R %d %s %d" % (pos + 1, pair[1], pair[0]))
    lines.append("END")
    return lines


def _better(cand, base):
    """Higher value wins; then cheaper, fewer legs, smaller sequence sum."""
    if cand[0] != base[0]:
        return cand[0] > base[0]
    if cand[1] != base[1]:
        return cand[1] < base[1]
    if cand[2] != base[2]:
        return cand[2] < base[2]
    return cand[3] < base[3]


def plan_trip(store, win_start, win_end):
    cands = []
    for rid in store.sorted_ids():
        leg = store.get(rid)
        if leg["start"] >= win_start and leg["end"] <= win_end:
            cands.append(leg)
    cands.sort(key=lambda leg: (leg["end"], leg["id"]))
    n = len(cands)
    prev = [0] * n
    for i in range(n):
        ptr = 0
        j = i - 1
        while j >= 0:
            if cands[j]["end"] <= cands[i]["start"]:
                ptr = j + 1
                break
            j -= 1
        prev[i] = ptr
    val = [0] * (n + 1)
    cost = [0] * (n + 1)
    cnt = [0] * (n + 1)
    seqsum = [0] * (n + 1)
    dist = [0] * (n + 1)
    take = [False] * (n + 1)
    for i in range(1, n + 1):
        leg = cands[i - 1]
        anchor = prev[i - 1]
        cand = (val[anchor] + value_of(leg), cost[anchor] + leg["cost"],
                cnt[anchor] + 1, seqsum[anchor] + leg["seq"])
        base = (val[i - 1], cost[i - 1], cnt[i - 1], seqsum[i - 1])
        if _better(cand, base):
            val[i] = cand[0]
            cost[i] = cand[1]
            cnt[i] = cand[2]
            seqsum[i] = cand[3]
            dist[i] = dist[anchor] + leg["dist"]
            take[i] = True
        else:
            val[i] = base[0]
            cost[i] = base[1]
            cnt[i] = base[2]
            seqsum[i] = base[3]
            dist[i] = dist[i - 1]
            take[i] = False
    chosen = []
    i = n
    while i > 0:
        if take[i]:
            chosen.append(cands[i - 1])
            i = prev[i - 1]
        else:
            i -= 1
    chosen.sort(key=lambda leg: (leg["start"], leg["id"]))
    lines = ["PLAN %d %d %d %d" % (val[n], cost[n], cnt[n], dist[n])]
    for leg in chosen:
        lines.append("P " + leg["id"])
    lines.append("END")
    return lines
