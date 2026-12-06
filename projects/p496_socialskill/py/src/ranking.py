"""Deterministic multi-key ranking over per-skill learner aggregates."""

from parser import clamp_range, parse_int, skill_index
from analytics import rank_line


def collect_candidates(state, skill):
    candidates = []
    for user in state.users:
        slot = user.skills[skill]
        if slot["attempts"] == 0:
            continue
        candidates.append((user, slot))
    return candidates


def sort_key(pair):
    user, slot = pair
    return (-slot["points"], slot["attempts"], user.uid)


def rank_command(state, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    skill = skill_index(args[0])
    if skill < 0:
        return ["ERR SKILL"]
    limit = clamp_range(parse_int(args[1]), 1, 100)
    if limit is None:
        return ["ERR K"]
    candidates = collect_candidates(state, skill)
    if len(candidates) == 0:
        return ["RANK EMPTY"]
    candidates.sort(key=sort_key)
    lines = []
    pos = 1
    for user, slot in candidates:
        if pos > limit:
            break
        lines.append(rank_line(pos, user, slot))
        pos += 1
    return lines
