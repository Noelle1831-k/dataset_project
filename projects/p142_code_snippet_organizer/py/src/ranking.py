"""Deterministic relevance ranking with explicit tie breakers."""

from parser import tag_csv


def relevance(item):
    return item.score * 100 + item.uses * 7 + len(item.tags) * 3 - item.size // 10


def rank_items(store, tag, limit):
    rows = []
    for item in store.all():
        if tag != "*" and tag not in item.tags:
            continue
        rows.append(item)
    rows.sort(key=lambda item: (-relevance(item), item.size, item.sid))
    return rows[:limit]


def format_rank(rows):
    lines = ["RANK {}".format(len(rows))]
    position = 1
    for item in rows:
        lines.append("POS {} {} {} {}".format(
            position, item.sid, relevance(item), item.uses))
        position += 1
    return lines


def rank_preview(rows, width):
    cells = []
    for item in rows:
        text = "{}:{}".format(item.sid, tag_csv(item.tags))
        cells.append(text[:width])
    return "|".join(cells)
