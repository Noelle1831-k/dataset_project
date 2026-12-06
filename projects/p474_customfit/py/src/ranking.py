"""Deterministic preference scoring and plan selection."""

import store as storelib

GOAL_PREF = {
    "strength": {"strength": 3, "cardio": 1, "mobility": 1},
    "cardio": {"strength": 1, "cardio": 3, "mobility": 1},
    "mobility": {"strength": 1, "cardio": 1, "mobility": 3},
    "loss": {"strength": 2, "cardio": 3, "mobility": 1},
}

MAX_PLAN_ITEMS = 5


def goal_weight(goal, category):
    table = GOAL_PREF.get(goal)
    if table is None:
        return 1
    return table.get(category, 1)


def exercise_score(profile, exercise):
    weight = goal_weight(profile["goal"], exercise["category"])
    closeness = 10 - abs(exercise["intensity"] - profile["level"])
    duration_bonus = 40 - exercise["duration"]
    if duration_bonus < 0:
        duration_bonus = 0
    return weight * 100 + closeness * 6 + duration_bonus


def order_candidates(profile, exercises):
    decorated = []
    for exercise in exercises:
        decorated.append((exercise_score(profile, exercise), exercise))
    decorated.sort(key=lambda pair: (-pair[0], pair[1]["eid"]))
    return [pair[1] for pair in decorated]


def plan_for_profile(store, uid, profile):
    ordered = order_candidates(profile, storelib.all_exercises(store))
    selected = []
    total = 0
    for exercise in ordered:
        if len(selected) >= MAX_PLAN_ITEMS:
            break
        if total + exercise["duration"] > profile["minutes"]:
            continue
        selected.append({"eid": exercise["eid"], "duration": exercise["duration"]})
        total += exercise["duration"]
    rest_days = 7 - min(7, (total + 29) // 30)
    return {"uid": uid, "items": selected, "total": total, "rest_days": rest_days}
