"""Aggregate battle statistics with integer floor means and ratios."""

import query


def mean_hp(state):
    alive_number, hp_sum = query.alive_summary(state)
    if alive_number == 0:
        return 0
    return hp_sum // alive_number


def health_percent(state):
    hp_sum = 0
    max_sum = 0
    for record in state["enemies"]:
        if record["alive"]:
            hp_sum += record["hp"]
            max_sum += record["maxhp"]
    if max_sum == 0:
        return 0
    return (hp_sum * 100) // max_sum


def stats_line(state):
    if not state["init"]:
        return "ERR NOINIT"
    total = len(state["enemies"])
    alive_number, hp_sum = query.alive_summary(state)
    dead_number, reward_sum = query.dead_summary(state)
    mean = mean_hp(state)
    percent = health_percent(state)
    return (
        "STATS n={0} a={1} d={2} kills={3} hp={4} reward={5} mean={6} "
        "pct={7} best={8} score={9}"
    ).format(
        total, alive_number, dead_number, state["kills"], hp_sum,
        reward_sum, mean, percent, state["best"], state["score"],
    )
