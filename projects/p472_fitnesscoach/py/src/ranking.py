"""Deterministic workout plan construction and multi-key ranking."""

from parser import MUSCLES, muscle_rank
from store import find_user, has_equip


def eligible(state, user):
    pool = []
    for exercise in state.exercises.values():
        if exercise.intensity > user.level + 1:
            continue
        if not has_equip(user, exercise.equip):
            continue
        pool.append(exercise)
    return pool


def better(left, right):
    if left.intensity != right.intensity:
        return left.intensity > right.intensity
    if left.cal != right.cal:
        return left.cal > right.cal
    return left.eid < right.eid


def pick_best(pool, muscle, remaining, chosen):
    best = None
    for exercise in pool:
        if exercise.muscle != muscle:
            continue
        if exercise.duration > remaining:
            continue
        used = False
        for item in chosen:
            if item.eid == exercise.eid:
                used = True
                break
        if used:
            continue
        if best is None or better(exercise, best):
            best = exercise
    return best


def build_plan(state, user, limit):
    pool = eligible(state, user)
    chosen = []
    remaining = user.max_duration
    calories = 0
    while len(chosen) < limit:
        added = False
        for muscle in MUSCLES:
            if len(chosen) >= limit:
                break
            best = pick_best(pool, muscle, remaining, chosen)
            if best is None:
                continue
            chosen.append(best)
            remaining -= best.duration
            calories += best.duration * best.cal
            added = True
        if not added:
            break
    return chosen, calories


def cmd_plan(state, args):
    if len(args) != 3:
        return ["ERR ARG"]
    user = find_user(state, args[1])
    if user is None:
        return ["ERR NOUSER"]
    limit = parse_limit(args[2])
    if limit is None:
        return ["ERR ARG"]
    chosen, calories = build_plan(state, user, limit)
    if not chosen:
        return ["ERR EMPTY"]
    total = 0
    for item in chosen:
        total += item.duration
    lines = ["PLAN %s %d %d %d" % (user.uid, len(chosen), total, calories)]
    index = 1
    for item in chosen:
        lines.append("ITEM %d %s %s %d %d" % (
            index, item.eid, item.muscle, item.duration, item.duration * item.cal))
        index += 1
    return lines


def parse_limit(text):
    if not text.isdigit():
        return None
    value = int(text)
    if value < 1 or value > 12:
        return None
    return value
