"""Deterministic multi-key ranking and top-k selection."""


def rank_key(rec):
    return (-rec["score"], -rec["year"], rec["id"])


def candidates(store, medium):
    out = []
    for rec in store.ordered():
        if medium == "*" or rec["medium"] == medium:
            out.append(rec)
    return out


def top_k(store, medium, k):
    pool = candidates(store, medium)
    pool.sort(key=rank_key)
    if k < len(pool):
        return pool[:k]
    return pool


def render(rows):
    lines = ["RANK %d" % len(rows)]
    pos = 1
    while pos <= len(rows):
        rec = rows[pos - 1]
        lines.append("POS %d %s %d %d" % (pos, rec["id"], rec["score"], rec["year"]))
        pos += 1
    return lines
