from functools import cmp_to_key
from store import all_items


def compare_score_rows(left, right):
    if left["score"] > right["score"]:
        return -1
    if left["score"] < right["score"]:
        return 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def sorted_rows(rows):
    return sorted(rows, key=cmp_to_key(compare_score_rows))


def score_order(store):
    return sorted_rows(all_items(store))


def range_scan(store, lo, hi):
    rows = []
    for item in all_items(store):
        if item["score"] < lo:
            continue
        if item["score"] > hi:
            continue
        rows.append(item)
    return sorted_rows(rows)


def by_category(store, cat):
    rows = []
    for item in all_items(store):
        if item["cat"] == cat:
            rows.append(item)
    return sorted_rows(rows)


def limit_rows(rows, k):
    kept = []
    idx = 0
    while idx < len(rows) and idx < k:
        kept.append(rows[idx])
        idx = idx + 1
    return kept


def match_count(rows):
    return len(rows)


def dense_rank(rows, key_fn):
    ranks = []
    pos = 0
    while pos < len(rows):
        if pos == 0:
            ranks.append(1)
        else:
            prev = rows[pos - 1]
            cur = rows[pos]
            if key_fn(cur) == key_fn(prev):
                ranks.append(ranks[pos - 1])
            else:
                ranks.append(pos + 1)
        pos = pos + 1
    return ranks
