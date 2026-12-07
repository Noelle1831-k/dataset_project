"""Predicate scanning, stable multi-key ordering and top-K ranking."""
from domain import validate_filter, validate_top


def _field(user, category, field):
    if field == "spent":
        return user["spends"].get(category, 0)
    if field == "budget":
        return user["budgets"].get(category, 0)
    if field == "id":
        return user["id"]
    return user["name"]


def filter_users(registry, pairs):
    query = validate_filter(pairs)
    cat = query["category"]
    rows = []
    for user in registry.users.values():
        if cat not in user["budgets"]:
            continue
        spent = user["spends"].get(cat, 0)
        if query["min"] <= spent <= query["max"]:
            rows.append(user)
    rows.sort(key=lambda user: user["id"])
    rows.sort(key=lambda user: _field(user, cat, query["sort"]),
              reverse=query["order"] == "desc")
    lines = ["FILTER count={} category={}".format(len(rows), cat)]
    for user in rows:
        spent = user["spends"].get(cat, 0)
        limit = user["budgets"].get(cat, 0)
        lines.append("ITEM id={} name={} spent={} limit={}".format(
            user["id"], user["name"], spent, limit))
    return lines


def rank_users(registry, pairs):
    query = validate_top(pairs)
    cat = query["category"]
    rows = []
    for user in registry.users.values():
        if cat is not None and cat not in user["budgets"]:
            continue
        score = (registry.total_spent(user) if cat is None
                 else user["spends"].get(cat, 0))
        rows.append((user["id"], score))
    rows.sort(key=lambda row: row[0])
    rows.sort(key=lambda row: row[1], reverse=True)
    chosen = rows[:query["n"]]
    label = "ALL" if cat is None else cat
    lines = ["TOP count={} requested={} category={}".format(
        len(chosen), query["n"], label)]
    for pos, row in enumerate(chosen, 1):
        lines.append("RANK pos={} id={} spent={}".format(pos, row[0], row[1]))
    return lines
