"""Deterministic scoring and top-K ranking."""

from parser import ROLE_BONUS


def class_score(item):
    bonus = ROLE_BONUS.get(item.role, 0)
    return item.atk * 3 + item.dfn * 2 + item.util * 4 + bonus


def sort_key(item):
    return (-class_score(item), item.cid)


def sorted_classes(store):
    items = list(store.classes)
    items.sort(key=sort_key)
    return items


def rank(store, k):
    items = sorted_classes(store)
    limit = k
    if limit > len(items):
        limit = len(items)
    lines = ["RANK k=%d count=%d" % (k, limit)]
    position = 1
    for item in items[:limit]:
        lines.append("POS %d %s %d" % (position, item.cid, class_score(item)))
        position += 1
    return lines
