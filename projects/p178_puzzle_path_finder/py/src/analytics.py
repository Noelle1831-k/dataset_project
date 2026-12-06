"""Integer scoring and aggregate report formatting."""

import query
import ranking


def score_state(state, optimal):
    """Score won runs with exact integer penalties; losers receive zero."""
    if not state.won or optimal < 0:
        return 0
    excess = state.arrow_count - optimal
    if excess < 0:
        excess = 0
    penalty = excess * 40 + state.moves * 5
    score = 1000 - penalty
    if score < 0:
        return 0
    return score


def eval_line(state):
    """Build the EVAL report using chain tracing and optimal ranking."""
    reachable, path_length = query.trace_chain(state)
    optimal = ranking.optimal_distance(state)
    score = score_state(state, optimal)
    return "EVAL reachable=%d path=%d won=%d pos=%d,%d moves=%d arrows=%d optimal=%d score=%d" % (
        reachable, path_length, 1 if state.won else 0,
        state.pos[0] + 1, state.pos[1] + 1, state.moves,
        state.arrow_count, optimal, score)


def stats_line(state):
    """Combine monotonic session counters with current-board measurements."""
    optimal = ranking.optimal_distance(state)
    score = score_state(state, optimal)
    return "STATS commands=%d ok=%d err=%d levels=%d places=%d rotates=%d steps=%d undos=%d wins=%d arrows=%d moves=%d walls=%d optimal=%d score=%d" % (
        state.commands, state.valid, state.errors, state.levels,
        state.places, state.rotates, state.steps, state.undos, state.wins,
        state.arrow_count, state.moves, state.wall_count, optimal, score)
