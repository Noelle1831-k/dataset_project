"""Deterministic multi-key ranking: score descending, then id ascending."""

from parser import MAX_RECORDS


def ranked(records):
    return sorted(records, key=lambda rec: (-rec.score, rec.id))


def top_k(store, k, sport):
    if sport is None:
        pool = store.all_records()
    else:
        pool = store.by_sport(sport)
    ordered = ranked(pool)
    limit = k
    if limit > MAX_RECORDS:
        limit = MAX_RECORDS
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def format_ranking(rows):
    lines = ["TOPK %d" % len(rows)]
    pos = 1
    for rec in rows:
        lines.append("RANK %d %d %d %s" % (pos, rec.id, rec.score, rec.athlete))
        pos += 1
    return lines
