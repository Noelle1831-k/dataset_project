"""Deterministic multi-key ranking of learned skills."""

from parser import parse_int


def skill_score(skill):
    if skill.rank <= 0:
        return 0
    return skill.power * skill.rank + (skill.tier - 1) * 10 * skill.rank


def top_skills(state, limit):
    learned = state.learned()
    learned.sort(key=lambda skill: (-skill_score(skill), skill.skill_id))
    return learned[:limit]


def cmd_top(state, args):
    if len(args) != 1:
        return "ERR ARGS"
    limit = parse_int(args[0], 0, 200)
    if limit is None:
        return "ERR ARG"
    rows = top_skills(state, limit)
    lines = ["TOP %d" % len(rows)]
    for pos, skill in enumerate(rows, 1):
        lines.append("RANK %d %d %s %d %d" % (
            pos, skill.skill_id, skill.name, skill.rank, skill_score(skill)))
    return "\n".join(lines)
