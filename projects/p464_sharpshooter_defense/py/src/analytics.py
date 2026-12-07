"""Aggregate battle statistics and integer report formatting."""

from parser import RIFLES


def acc_bps(unit):
    """Shot accuracy in basis points, floored for exact cross-language parity."""
    if unit.shots <= 0:
        return 0
    return unit.hits * 10000 // unit.shots


def mean_kills(state):
    if len(state.units) == 0:
        return 0
    return state.kills // len(state.units)


def median_kills(state):
    """Lower median over per-unit kill counts."""
    if len(state.units) == 0:
        return 0
    values = []
    for unit in state.units:
        values.append(unit.kills)
    values.sort()
    return values[(len(values) - 1) // 2]


def cmd_stats(state):
    if not state.inited:
        return ["ERR NO_INIT"]
    rate = 0
    if state.shots > 0:
        rate = state.hits * 10000 // state.shots
    line = "STATS UNITS=%d SHOTS=%d HITS=%d KILLS=%d LEAKS=%d ACC=%d CREDITS=%d BASE=%d TICK=%d AVG=%d MEDIAN=%d" % (
        len(state.units), state.shots, state.hits, state.kills, state.leaks,
        rate, state.credits, state.base_hp, state.tick, mean_kills(state),
        median_kills(state))
    return [line]


def rifle_table_lines():
    """Static rifle catalogue used by the ARSENAL query."""
    lines = ["ARSENAL %d" % len(RIFLES)]
    for rifle in RIFLES:
        lines.append("RIFLE %s POWER=%d RANGE=%d ACC=%d COST=%d" % (
            rifle["name"], rifle["power"], rifle["range"], rifle["acc"],
            rifle["cost"]))
    return lines
