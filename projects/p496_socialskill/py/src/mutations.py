"""State transitions for USER, EXERCISE, LOG and GOAL commands."""

from parser import (clamp_range, has_args, is_ident, parse_int, skill_index,
                    skill_name)
from history import record


def awarded_points(base, score):
    value = base * score // 100
    if score >= 90:
        value += 5
    if score < 50:
        value //= 2
    return value


def cmd_user(state, stack, args):
    if not has_args(args, 2):
        return ["ERR ARGS"]
    uid = args[0]
    if not is_ident(uid):
        return ["ERR ID"]
    level = clamp_range(parse_int(args[1]), 1, 10)
    if level is None:
        return ["ERR LEVEL"]
    if state.find_user(uid) is not None:
        return ["ERR USER_EXISTS"]
    state.add_user(uid, level)
    record(stack, "USER", None)
    return ["OK USER %s %d" % (uid, level)]


def cmd_exercise(state, stack, args):
    if not has_args(args, 3):
        return ["ERR ARGS"]
    eid = args[0]
    if not is_ident(eid):
        return ["ERR ID"]
    skill = skill_index(args[1])
    if skill < 0:
        return ["ERR SKILL"]
    difficulty = clamp_range(parse_int(args[2]), 1, 5)
    if difficulty is None:
        return ["ERR DIFF"]
    if state.find_exercise(eid) is not None:
        return ["ERR EX_EXISTS"]
    state.add_exercise(eid, skill, difficulty)
    record(stack, "EXERCISE", None)
    return ["OK EXERCISE %s %s %d" % (eid, skill_name(skill), difficulty)]


def cmd_log(state, stack, args):
    if not has_args(args, 3):
        return ["ERR ARGS"]
    uid = args[0]
    eid = args[1]
    if not is_ident(uid) or not is_ident(eid):
        return ["ERR ID"]
    user = state.find_user(uid)
    if user is None:
        return ["ERR UNKNOWN_USER"]
    ex = state.find_exercise(eid)
    if ex is None:
        return ["ERR UNKNOWN_EX"]
    score = clamp_range(parse_int(args[2]), 0, 100)
    if score is None:
        return ["ERR SCORE"]
    gain = awarded_points(ex.base, score)
    user.attempts += 1
    user.points += gain
    user.score_sum += score
    if score > user.best:
        user.best = score
    slot = user.skills[ex.skill]
    slot["attempts"] += 1
    slot["points"] += gain
    slot["score_sum"] += score
    from store import LogRecord
    rec = LogRecord(uid, eid, ex.skill, score, gain)
    state.append_log(rec)
    record(stack, "LOG", rec)
    lines = ["LOG %s %s %d %d" % (uid, eid, gain, user.points)]
    if user.goal > 0 and user.points >= user.goal:
        lines.append("GOAL_MET %s %d" % (uid, user.points))
    return lines


def cmd_goal(state, stack, args):
    if not has_args(args, 2):
        return ["ERR ARGS"]
    uid = args[0]
    if not is_ident(uid):
        return ["ERR ID"]
    target = clamp_range(parse_int(args[1]), 0, 100000)
    if target is None:
        return ["ERR GOAL"]
    user = state.find_user(uid)
    if user is None:
        return ["ERR UNKNOWN_USER"]
    previous = user.goal
    user.goal = target
    record(stack, "GOAL", {"uid": uid, "prev": previous})
    return ["OK GOAL %s %d" % (uid, target)]
