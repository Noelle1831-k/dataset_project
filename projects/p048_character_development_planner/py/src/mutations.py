"""State transitions for initialization, skill registration and allocation."""

from parser import parse_int, parse_name
from store import Skill, MAX_RANK


def cmd_init(state, history, args):
    if len(args) != 3:
        return "ERR ARGS"
    level = parse_int(args[0], 1, 100)
    xp = parse_int(args[1], 0, 1000000000)
    points = parse_int(args[2], 0, 1000000000)
    if level is None or xp is None or points is None:
        return "ERR ARG"
    state.reset(level, xp, points)
    history.clear()
    return "OK INIT %d %d %d" % (level, xp, points)


def cmd_add(state, history, args):
    if len(args) != 6:
        return "ERR ARGS"
    skill_id = parse_int(args[0], 1, 1000000)
    name = parse_name(args[1])
    cost = parse_int(args[2], 1, 100000)
    power = parse_int(args[3], 0, 100000)
    tier = parse_int(args[4], 1, 5)
    req_level = parse_int(args[5], 1, 100)
    if skill_id is None or cost is None or power is None:
        return "ERR ARG"
    if tier is None or req_level is None:
        return "ERR ARG"
    if name is None:
        return "ERR NAME"
    if state.find(skill_id) is not None:
        return "ERR DUP"
    if len(state.skills) >= 200:
        return "ERR FULL"
    history.record(state, "ADD")
    state.add(Skill(skill_id, name, cost, power, tier, req_level))
    return "OK ADD %d" % skill_id


def cmd_plan(state, history, args):
    if len(args) != 2:
        return "ERR ARGS"
    skill_id = parse_int(args[0], 1, 1000000)
    target = parse_int(args[1], 0, MAX_RANK)
    if skill_id is None or target is None:
        return "ERR ARG"
    skill = state.find(skill_id)
    if skill is None:
        return "ERR ID"
    if target == skill.rank:
        return "OK PLAN %d %d %d" % (skill_id, target, state.skill_points)
    if target > skill.rank:
        if state.level < skill.req_level:
            return "ERR LEVEL"
        charge = (target - skill.rank) * skill.cost
        if charge > state.skill_points:
            return "ERR POINTS"
        history.record(state, "PLAN")
        state.skill_points -= charge
    else:
        refund = (skill.rank - target) * skill.cost
        history.record(state, "PLAN")
        state.skill_points += refund
    skill.rank = target
    return "OK PLAN %d %d %d" % (skill_id, target, state.skill_points)
