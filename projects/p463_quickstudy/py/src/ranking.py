"""Deterministic score ranking and budgeted study planning."""

import functools

import parser
import store


def score(record):
    bonus = (600 - record["minutes"]) // 10
    return record["rating"] * 100 + bonus


def ranked_records():
    records = list(store.items)
    records.sort(key=lambda record: (-score(record), record["id"]))
    return records


def top(payload):
    limit = parser.parse_int(payload)
    if limit is None or limit < 1 or limit > 100:
        return ["ERR INVALID_LIMIT"]
    records = ranked_records()
    count = min(limit, len(records))
    lines = ["TOP " + str(count)]
    for index in range(count):
        record = records[index]
        lines.append("R " + str(index + 1) + "|" + record["id"] + "|" + str(score(record)))
    return lines


def plan_compare(left, right):
    cross_left = left["rating"] * right["minutes"]
    cross_right = right["rating"] * left["minutes"]
    if cross_left > cross_right:
        return -1
    if cross_left < cross_right:
        return 1
    if left["rating"] != right["rating"]:
        return -1 if left["rating"] > right["rating"] else 1
    if left["minutes"] != right["minutes"]:
        return -1 if left["minutes"] < right["minutes"] else 1
    if left["id"] < right["id"]:
        return -1
    if left["id"] > right["id"]:
        return 1
    return 0


def plan(payload):
    fields = parser.split_fields(payload)
    if len(fields) != 2:
        return ["ERR SYNTAX"]
    category = fields[0]
    if not parser.valid_category(category):
        return ["ERR INVALID_CATEGORY"]
    category = parser.normalize_category(category)
    budget = parser.parse_int(fields[1])
    if budget is None or budget < 1 or budget > 10000:
        return ["ERR INVALID_BUDGET"]
    candidates = []
    for record in store.items:
        if record["category"] == category:
            candidates.append(record)
    candidates.sort(key=functools.cmp_to_key(plan_compare))
    selected = []
    remaining = budget
    total_minutes = 0
    total_rating = 0
    for record in candidates:
        if record["minutes"] <= remaining:
            selected.append(record)
            remaining -= record["minutes"]
            total_minutes += record["minutes"]
            total_rating += record["rating"]
    lines = ["PLAN " + category + "|" + str(len(selected))]
    lines[0] += "|" + str(total_minutes) + "|" + str(total_rating)
    for record in selected:
        lines.append("P " + record["id"] + "|" + str(record["minutes"]) + "|" + str(record["rating"]))
    return lines
