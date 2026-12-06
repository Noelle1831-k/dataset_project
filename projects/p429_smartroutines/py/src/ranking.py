import parser


def candidate_score(item, user):
    score = parser.goal_bonus(user["goal"], item["category"])
    score += 50 - 10 * abs(item["intensity"] - user["level"])
    if item["equipment"] == user["equipment"]:
        score += 20
    return score


def eligible_items(state, user):
    result = []
    limit = parser.equipment_tier(user["equipment"])
    for item in state["exercises"].values():
        if parser.equipment_tier(item["equipment"]) <= limit:
            copy = dict(item)
            copy["score"] = candidate_score(item, user)
            result.append(copy)
    result.sort(key=lambda item: (-item["score"], -item["intensity"], item["id"]))
    return result


def build_route(state, user):
    candidates = eligible_items(state, user)
    remaining = user["max_minutes"]
    chosen = []
    for item in candidates:
        if len(chosen) >= 8:
            break
        if item["minutes"] > remaining:
            continue
        chosen.append({"id": item["id"], "name": item["name"],
                       "category": item["category"], "minutes": item["minutes"],
                       "intensity": item["intensity"], "equipment": item["equipment"],
                       "calories": item["calories"], "popularity": item["popularity"]})
        remaining -= item["minutes"]
    return chosen


def top_exercises(state, count, category=None):
    items = list(state["exercises"].values())
    if category is not None:
        items = [item for item in items if item["category"] == category]
    items.sort(key=lambda item: (-item["popularity"], -item["intensity"], item["id"]))
    return items[:count]
