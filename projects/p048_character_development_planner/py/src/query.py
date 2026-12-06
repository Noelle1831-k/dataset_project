"""Catalog filtering and deterministic ascending-ID listing."""

from parser import parse_int


def matches(skill, tier, max_cost):
    if tier != 0 and skill.tier != tier:
        return False
    if skill.cost > max_cost:
        return False
    return True


def filter_skills(state, tier, max_cost):
    result = []
    for skill in state.skills:
        if matches(skill, tier, max_cost):
            result.append(skill)
    result.sort(key=lambda skill: skill.skill_id)
    return result


def cmd_list(state, args):
    if len(args) != 2:
        return "ERR ARGS"
    tier = parse_int(args[0], 0, 5)
    max_cost = parse_int(args[1], 0, 100000)
    if tier is None or max_cost is None:
        return "ERR ARG"
    rows = filter_skills(state, tier, max_cost)
    lines = ["LIST %d" % len(rows)]
    for skill in rows:
        lines.append("SKILL %d %s %d %d %d %d %d %d" % (
            skill.skill_id, skill.name, skill.rank, skill.cost, skill.power,
            skill.tier, skill.req_level, skill.score()))
    return "\n".join(lines)
