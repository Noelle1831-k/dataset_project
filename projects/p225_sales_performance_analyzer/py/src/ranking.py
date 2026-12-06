"""Representative aggregation, deterministic ordering and top-K slices."""

from parser import expect_range, parse_limit, parse_region


def aggregate(store, region):
    totals = {}
    ids = store.ids_sorted()
    i = 0
    while i < len(ids):
        rec = store.records[ids[i]]
        i += 1
        if region is not None and rec["region"] != region:
            continue
        slot = totals.get(rec["rep"])
        if slot is None:
            totals[rec["rep"]] = {
                "rep": rec["rep"],
                "total": rec["amount"],
                "units": rec["units"],
                "count": 1,
            }
        else:
            slot["total"] += rec["amount"]
            slot["units"] += rec["units"]
            slot["count"] += 1
    rows = []
    for rep in totals:
        rows.append(totals[rep])
    return rows


def rank_rows(rows):
    rows.sort(key=lambda row: (-row["total"], -row["units"], row["rep"]))
    return rows


def top_k(rows, k):
    ordered = rank_rows(rows)
    if k >= len(ordered):
        return ordered
    return ordered[:k]


def apply_rank(store, tokens):
    n = expect_range(tokens, 2, 3)
    k = parse_limit(tokens[1])
    region = None
    if n == 3:
        region = parse_region(tokens[2])
    rows = top_k(aggregate(store, region), k)
    out = ["RANK " + str(len(rows))]
    pos = 1
    for row in rows:
        out.append("POS " + str(pos) + " " + row["rep"] + " " +
                   str(row["total"]) + " " + str(row["units"]))
        pos += 1
    return out
