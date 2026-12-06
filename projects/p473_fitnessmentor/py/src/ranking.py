"""Deterministic suitability scoring, top-K ranking and plan synthesis."""

from parser import MUSCLES, ID_LIMIT
from store import PLAN_LIMIT, find_member
from query import collect_eligible

GOAL_PREF = {
    "strength": ("push", "pull", "legs"),
    "endurance": ("cardio", "legs", "core"),
    "weightloss": ("cardio", "core", "legs"),
    "mobility": ("core", "pull", "legs"),
}


def score(exercise, member):
    """Integer suitability score; no floating point anywhere."""
    diff = exercise["intensity"] - member["level"]
    if diff < 0:
        diff = -diff
    total = 1000 + (300 - 60 * diff)
    minutes = exercise["minutes"]
    if minutes <= 30:
        total += 150
    elif minutes <= 60:
        total += 75
    else:
        total += 25
    if exercise["muscle"] in GOAL_PREF[member["goal"]]:
        total += 200
    if exercise["equip"] != "none":
        total += 250
    return total


def pick_best(pool, member, chosen_ids, remaining):
    """Highest score that still fits; ties resolved by ascending id."""
    best = None
    best_score = -1
    for exercise in pool:
        if exercise["id"] in chosen_ids:
            continue
        if exercise["minutes"] > remaining:
            continue
        current = score(exercise, member)
        if current > best_score:
            best = exercise
            best_score = current
        elif current == best_score and best is not None:
            if exercise["id"] < best["id"]:
                best = exercise
    return best


def build_plan(store, member):
    """Greedy diversity pass then best-fit fill pass."""
    remaining = member["budget"]
    chosen = []
    chosen_ids = set()
    pool = collect_eligible(store, member, None)
    for muscle in MUSCLES:
        if len(chosen) >= PLAN_LIMIT:
            break
        best = None
        best_score = -1
        for exercise in pool:
            if exercise["muscle"] != muscle:
                continue
            if exercise["id"] in chosen_ids:
                continue
            if exercise["minutes"] > remaining:
                continue
            current = score(exercise, member)
            if current > best_score:
                best = exercise
                best_score = current
            elif current == best_score and best is not None:
                if exercise["id"] < best["id"]:
                    best = exercise
        if best is not None:
            chosen.append(best)
            chosen_ids.add(best["id"])
            remaining -= best["minutes"]
    while len(chosen) < PLAN_LIMIT:
        best = pick_best(pool, member, chosen_ids, remaining)
        if best is None:
            break
        chosen.append(best)
        chosen_ids.add(best["id"])
        remaining -= best["minutes"]
    return chosen


def cmd_plan(store, toks):
    """PLAN member"""
    if len(toks) != 2:
        return ["ERR BAD_ARGS"]
    member_id = toks[1]
    if len(member_id) == 0 or len(member_id) > ID_LIMIT:
        return ["ERR BAD_ID"]
    member = find_member(store, member_id)
    if member is None:
        return ["ERR NO_MEMBER"]
    if not member["has_budget"]:
        return ["ERR NO_BUDGET"]
    plan = build_plan(store, member)
    if len(plan) == 0:
        return ["ERR NO_PLAN"]
    total = 0
    for exercise in plan:
        total += exercise["minutes"]
    lines = ["PLAN %s %d %d" % (member_id, len(plan), total)]
    for exercise in plan:
        lines.append("EX %s %s %d" % (exercise["id"], exercise["muscle"], exercise["minutes"]))
    return lines


def cmd_rank(store, toks):
    """RANK member k"""
    if len(toks) != 3:
        return ["ERR BAD_ARGS"]
    member_id = toks[1]
    if len(member_id) == 0 or len(member_id) > ID_LIMIT:
        return ["ERR BAD_ID"]
    k = 0
    token = toks[2]
    if len(token) == 0 or len(token) > 4:
        return ["ERR BAD_NUM"]
    for ch in token:
        if ch < "0" or ch > "9":
            return ["ERR BAD_NUM"]
        k = k * 10 + (ord(ch) - 48)
    if k < 1 or k > 20:
        return ["ERR RANGE"]
    member = find_member(store, member_id)
    if member is None:
        return ["ERR NO_MEMBER"]
    pool = collect_eligible(store, member, None)
    ordered = sorted(pool, key=lambda ex: (-score(ex, member), ex["id"]))
    shown = ordered[:k]
    lines = ["RANK %s %d" % (member_id, len(shown))]
    pos = 1
    for exercise in shown:
        lines.append("%d %s %d" % (pos, exercise["id"], score(exercise, member)))
        pos += 1
    return lines
