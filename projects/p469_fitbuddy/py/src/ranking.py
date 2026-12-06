"""Deterministic scoring, multi-key ranking and plan synthesis."""

from parser import arity, in_range, parse_int

METRICS = ("cal", "intensity", "minutes")


def goal_score(goal, ex):
    """Integer-only priority score; larger means better fit for the goal."""
    if goal == "loss":
        return ex.cal * 2 + ex.minutes - ex.intensity * 3
    if goal == "gain":
        return ex.intensity * 4 + ex.sets * 2 + ex.cal
    if goal == "endurance":
        return ex.minutes * 2 + ex.sets * 5
    return ex.intensity * 2 + ex.minutes


def metric_value(ex, metric):
    """Read the numeric ranking key selected by the metric keyword."""
    if metric == "cal":
        return ex.cal
    if metric == "intensity":
        return ex.intensity
    return ex.minutes


def rank_exercises(store, tokens):
    """RANK metric k -> descending metric, ascending id tie-break."""
    if not arity(tokens, 3):
        return ["ERR ARG"]
    metric = tokens[1]
    if metric not in METRICS:
        return ["ERR ARG"]
    k = parse_int(tokens[2])
    if k is None:
        return ["ERR ARG"]
    if not in_range(k, 1, 20):
        return ["ERR RANGE"]
    pool = [store.exercises[i] for i in store.sorted_ids()]
    pool.sort(key=lambda e: (-metric_value(e, metric), e.exid))
    take = k if k < len(pool) else len(pool)
    lines = ["RANK " + str(take)]
    index = 0
    while index < take:
        ex = pool[index]
        lines.append(ex.exid + " " + str(metric_value(ex, metric)))
        index += 1
    return lines


def rank_pool(store):
    """Goal-aware ordering shared by the plan builder."""
    pool = store.eligible()
    pool.sort(key=lambda e: (-goal_score(store.goal, e), e.exid))
    return pool


def build_plan(store, tokens):
    """PLAN n -> muscle-diverse goal plan with integer burn totals."""
    if not arity(tokens, 2):
        return ["ERR ARG"]
    n = parse_int(tokens[1])
    if n is None:
        return ["ERR ARG"]
    if not in_range(n, 1, 12):
        return ["ERR RANGE"]
    if store.goal is None:
        return ["ERR NOGOAL"]
    pool = store.eligible()
    if not pool:
        return ["ERR NOPOOL"]
    ranked = rank_pool(store)
    chosen = []
    used = {}
    for ex in ranked:
        if len(chosen) >= n:
            break
        if ex.muscle in used:
            continue
        used[ex.muscle] = True
        chosen.append(ex)
    for ex in ranked:
        if len(chosen) >= n:
            break
        if ex in chosen:
            continue
        chosen.append(ex)
    lines = ["PLAN " + str(len(chosen))]
    total_minutes = 0
    total_kcal = 0
    for ex in chosen:
        score = goal_score(store.goal, ex)
        lines.append(ex.exid + " " + ex.name + " " + ex.muscle + " "
                     + str(ex.intensity) + " " + str(ex.minutes) + " " + str(score))
        total_minutes += ex.minutes
        total_kcal += (ex.cal * ex.minutes) // 30
    lines.append("TOTAL " + str(total_minutes) + " " + str(total_kcal))
    return lines
