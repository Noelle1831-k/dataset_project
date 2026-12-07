"""Aggregate statistics and company valuation reporting."""

from mutations import trunc_div, tick_revenue, tick_opex
from store import DEPTS


def net_total(state):
    return state["total_rev"] - state["total_opex"]


def median_net(state):
    nets = state["nets"]
    if not nets:
        return 0
    ordered = sorted(nets)
    return ordered[(len(ordered) - 1) // 2]


def runway_ticks(state):
    burn = tick_opex(state) - tick_revenue(state)
    if burn <= 0:
        return 9999
    if state["cash"] <= 0:
        return 0
    return state["cash"] // burn


def stats_lines(state):
    ticks = state["ticks"]
    net = net_total(state)
    average = trunc_div(net, ticks) if ticks > 0 else 0
    return [
        "STATS " + str(ticks),
        "REVENUE " + str(state["total_rev"]),
        "OPEX " + str(state["total_opex"]),
        "INVESTED " + str(state["invested"]),
        "NET " + str(net),
        "AVG " + str(average),
        "MEDIAN " + str(median_net(state)),
        "BEST " + str(state["best"]),
        "WORST " + str(state["worst"]),
        "CASH " + str(state["cash"]),
        "RUNWAY " + str(runway_ticks(state)),
    ]


def valuation_of(state):
    level_sum = 0
    for name in DEPTS:
        level_sum += state["levels"][name]
    return state["cash"] + net_total(state) * 4 + level_sum * 250000


def grade_for(valuation):
    if valuation >= 10000000:
        return "AAA"
    if valuation >= 4000000:
        return "AA"
    if valuation >= 1000000:
        return "A"
    if valuation >= 0:
        return "BBB"
    if valuation >= -5000000:
        return "B"
    return "C"


def eval_lines(state):
    valuation = valuation_of(state)
    return ["EVAL " + str(valuation) + " " + grade_for(valuation)]
