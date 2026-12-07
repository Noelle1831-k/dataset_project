"""Risk ordering with stable multi-key tie-breaking."""

from functools import cmp_to_key


def severity_key(threat):
    return threat.severity


def size_key(threat):
    return threat.size


def compare_threats(left, right):
    if severity_key(left) > severity_key(right):
        return -1
    if severity_key(left) < severity_key(right):
        return 1
    if size_key(left) > size_key(right):
        return -1
    if size_key(left) < size_key(right):
        return 1
    if left.ident < right.ident:
        return -1
    if left.ident > right.ident:
        return 1
    return 0


def rank_threats(records):
    return sorted(records, key=cmp_to_key(compare_threats))


def top_k(records, limit):
    ordered = rank_threats(records)
    if limit <= 0:
        return []
    return ordered[:limit]
