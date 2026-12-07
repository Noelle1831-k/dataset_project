"""Predicate filtering, deterministic ordering, and top-K ranking."""

from domain import EQUIP_RANK
from lexer import read_choice, read_int, valid_id

SORT_KEYS = ("id", "adherence", "load", "weekly")


def _state(user):
    if user.plan is None:
        return "NONE"
    return "ACTIVE" if user.plan.revision == user.revision else "STALE"


def _metric_value(user, key):
    if key == "adherence":
        return user.adherence
    if user.plan is None:
        return 0
    if key == "load":
        return user.plan.total_load
    return user.plan.weekly_minutes


def filter_users(repo, args):
    allowed = {"level", "goal", "days", "equipment", "min_adherence",
               "sort", "order", "limit"}
    if any(key not in allowed for key in args):
        return ["ERR FIELD"]
    filters = {}
    checks = (
        ("level", 1, 5), ("days", 2, 7), ("min_adherence", 0, 100),
        ("limit", 1, 20),
    )
    for key, low, high in checks:
        if key in args:
            value, err = read_int(args[key], low, high)
            if err:
                return ["ERR " + err]
            filters[key] = value
    if "goal" in args:
        value, err = read_choice(args["goal"], ("strength", "endurance", "weight_loss", "mobility"))
        if err:
            return ["ERR " + err]
        filters["goal"] = value
    if "equipment" in args:
        value, err = read_choice(args["equipment"], ("bodyweight", "basic", "gym"))
        if err:
            return ["ERR " + err]
        filters["equipment"] = value
    sort_key, err = read_choice(args.get("sort", "id"), SORT_KEYS)
    if err:
        return ["ERR " + err]
    order, err = read_choice(args.get("order", "asc"), ("asc", "desc"))
    if err:
        return ["ERR " + err]
    limit = filters.get("limit", 20)

    matched = []
    for user in repo.values():
        if "level" in filters and user.level != filters["level"]:
            continue
        if "goal" in filters and user.goal != filters["goal"]:
            continue
        if "days" in filters and user.days != filters["days"]:
            continue
        if "equipment" in filters and user.equipment != filters["equipment"]:
            continue
        if "min_adherence" in filters and user.adherence < filters["min_adherence"]:
            continue
        matched.append(user)
    matched.sort(key=lambda item: item.user_id)
    if sort_key != "id":
        matched.sort(key=lambda item: _metric_value(item, sort_key), reverse=(order == "desc"))
    elif order == "desc":
        matched.sort(key=lambda item: item.user_id, reverse=True)
    shown = matched[:limit]
    lines = ["OK FILTER count=%d" % len(matched)]
    for user in shown:
        plan_id = user.plan.plan_id if user.plan is not None else "none"
        lines.append("FILTER id=%s level=%d goal=%s days=%d minutes=%d equipment=%s "
                     "adherence=%d plan=%s state=%s" %
                     (user.user_id, user.level, user.goal, user.days, user.minutes,
                      user.equipment, user.adherence, plan_id, _state(user)))
    return lines


def leaderboard(repo, args):
    if any(key not in {"metric", "top"} for key in args):
        return ["ERR FIELD"]
    if "metric" not in args or "top" not in args:
        return ["ERR VALUE"]
    metric, err = read_choice(args["metric"], ("adherence", "load", "weekly"))
    if err:
        return ["ERR " + err]
    top, err = read_int(args["top"], 1, 20)
    if err:
        return ["ERR " + err]
    ranked = sorted(repo.values(), key=lambda item: (-_metric_value(item, metric), item.user_id))
    lines = ["OK LEADERBOARD metric=%s count=%d" % (metric, min(top, len(ranked)))]
    for position, user in enumerate(ranked[:top], 1):
        lines.append("RANK %d id=%s value=%d" %
                     (position, user.user_id, _metric_value(user, metric)))
    return lines
