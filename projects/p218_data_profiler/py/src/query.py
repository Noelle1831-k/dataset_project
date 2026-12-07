"""Predicate filtering and range scans over active records."""

from parser import parse_int


def text_value(record, field):
    if field == "name":
        return record.name
    return record.city


def score_match(score, op, raw):
    missing = score < 0
    if raw == "_":
        if op == "=":
            return missing
        if op == "!=":
            return not missing
        return False
    target = parse_int(raw)
    if target is None or missing:
        return False
    if op == "=":
        return score == target
    if op == "!=":
        return score != target
    if op == "<":
        return score < target
    if op == "<=":
        return score <= target
    if op == ">":
        return score > target
    if op == ">=":
        return score >= target
    return False


def text_match(value, op, target):
    missing = value == "_"
    if target == "_":
        if op == "=":
            return missing
        if op == "!=":
            return not missing
        return False
    if missing:
        return False
    if op == "=":
        return value == target
    if op == "!=":
        return value != target
    if op == "~":
        return target in value
    return False


def run_query(store, field, op, target):
    rows = []
    for record in store.all():
        if field == "score":
            if score_match(record.score, op, target):
                rows.append(record)
        elif text_match(text_value(record, field), op, target):
            rows.append(record)
    return rows
