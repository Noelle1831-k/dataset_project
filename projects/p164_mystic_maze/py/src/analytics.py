"""Aggregate statistics: totals, integer mean, lower median and top scorer."""

import parser
import store
import query


def mean_danger(state):
    if state.n < 1:
        return 0
    return query.danger_sum(state) // state.n


def cleared_percent(state):
    if state.n < 1:
        return 0
    return (store.count_cleared(state) * 100) // state.n


def cmd_stats(state, hist, args):
    if not parser.arity_ok(args, 0):
        return ["ERR SYNTAX"]
    if state.n < 1:
        return ["ERR STATE"]
    mean = mean_danger(state)
    median = query.median_danger(state)
    top = query.top_hero_id(state)
    alive = query.alive_count(state)
    cleared = store.count_cleared(state)
    hp_total = store.living_hp(state)
    density = cleared_percent(state)
    return ["STATS chambers=%d cleared=%d loot=%d alive=%d mean=%d median=%d top=%d hp=%d density=%d"
            % (state.n, cleared, state.loot_total, alive, mean, median, top, hp_total, density)]
