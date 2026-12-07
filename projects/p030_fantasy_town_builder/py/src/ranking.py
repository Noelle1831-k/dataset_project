"""Deterministic building scoring and multi-key ranking."""
import store


def adjacent(left, right):
    difference = abs(left - right)
    if difference == 1:
        return True
    return (left == 1 and right == store.MAX_SLOTS) or \
        (right == 1 and left == store.MAX_SLOTS)


def score_of(town, item):
    info = store.type_info(item["type"])
    score = info["score"] + item["level"] * 10
    for other in town.buildings:
        if other["id"] == item["id"]:
            continue
        if other["type"] != "park":
            continue
        if adjacent(item["slot"], other["slot"]):
            score += 8
    return score


def rank_rows(town, limit):
    rows = []
    for item in town.buildings:
        rows.append((item["id"], score_of(town, item)))
    rows.sort(key=lambda pair: (-pair[1], pair[0]))
    count = min(limit, len(rows))
    return rows[:count]


def best_score(town):
    rows = rank_rows(town, 1)
    return rows[0][1] if len(rows) > 0 else 0
