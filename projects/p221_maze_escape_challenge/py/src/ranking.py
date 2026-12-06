"""Deterministic multi-key ranking of completed escape runs."""

from parser import parse_positive

MAX_RANK = 100


def ordered_runs(runs):
    return sorted(runs, key=lambda run: (run.ticks, run.moves, -run.level, run.run_id))


def rank_lines(game, token):
    count = parse_positive(token, MAX_RANK)
    if count is None:
        return ["ERR ARG"]
    ordered = ordered_runs(game.runs)
    if len(ordered) == 0:
        return ["RANK EMPTY"]
    shown = ordered[:count]
    lines = ["RANK %d" % len(shown)]
    position = 1
    for run in shown:
        lines.append(
            "%d level=%d ticks=%d moves=%d run=%d"
            % (position, run.level, run.ticks, run.moves, run.run_id)
        )
        position += 1
    return lines
