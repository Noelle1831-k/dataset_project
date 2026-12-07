"""Deterministic score ranking with id tie-breaking."""

from parser import parse_int

MAX_LIMIT = 4096


def rank_key(row):
    return (-row.score, row.id)


def eligible_rows(store):
    rows = []
    for row in store.all():
        if row.score >= 0:
            rows.append(row)
    return rows


def order_rows(rows):
    ordered = list(rows)
    ordered.sort(key=rank_key)
    return ordered


def limited_rows(ordered, limit):
    if limit >= len(ordered):
        return ordered
    result = []
    index = 0
    while index < limit:
        result.append(ordered[index])
        index += 1
    return result


def rank_rows(store, limit):
    ordered = order_rows(eligible_rows(store))
    return limited_rows(ordered, limit)


def parse_limit(text):
    value = parse_int(text)
    if value is None or value < 0 or value > MAX_LIMIT:
        return None
    return value
