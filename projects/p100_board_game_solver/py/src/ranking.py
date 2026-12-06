"""Deterministic plan search (EVAL) and multi-key ranking (RANK)."""

from store import is_ready, sorted_ids
from query import active_players, cell_at

PLAN_STEPS = (-3, -2, -1, 1, 2, 3)


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def candidate(state, player, step):
    """Score a candidate step; None when the move is unaffordable."""
    cost = abs(step) * 2
    if cost > player["res"]:
        return None
    raw = player["pos"] + step
    target = clamp(raw, 0, state.n - 1)
    score = cell_at(state, target) * 10 - cost * 3
    if target == state.n - 1:
        score += 6
    if target != raw:
        score -= 4
    return (score, target)


def better(step, score, best_step, best_score):
    if best_step is None:
        return True
    if score != best_score:
        return score > best_score
    if abs(step) != abs(best_step):
        return abs(step) < abs(best_step)
    return step < best_step


def best_move(state, player):
    best_step = None
    best_score = 0
    for step in PLAN_STEPS:
        scored = candidate(state, player, step)
        if scored is None:
            continue
        score = scored[0]
        if better(step, score, best_step, best_score):
            best_step = step
            best_score = score
    return (best_step, best_score)


def cmd_eval(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    ids = sorted_ids(state)
    if not ids:
        return ["EVAL NONE"]
    lines = []
    for pid in ids:
        step, score = best_move(state, state.players[pid])
        if step is None:
            lines.append("BEST %s NONE 0" % pid)
        else:
            lines.append("BEST %s %d %d" % (pid, step, score))
    return lines


def rank_key(player):
    return (-player["score"], -player["res"], player["id"])


def ranked_players(state):
    return sorted(active_players(state), key=rank_key)


def cmd_rank(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    rows = ranked_players(state)
    if not rows:
        return ["RANK NONE"]
    lines = []
    for player in rows:
        lines.append("RANK %s %d %d" % (player["id"], player["score"], player["res"]))
    return lines
