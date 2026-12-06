"""Aggregate statistics and ASCII export rendering for the collage canvas."""

import parser as P
import ranking


def stats(state, toks):
    if not P.argc_is(toks, (1,)):
        return ["ERR E_SYNTAX"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    count = len(state["items"])
    total = 0
    borders = 0
    fx = [0, 0, 0, 0]
    for it in state["items"]:
        total += it["w"] * it["h"]
        borders += it["border"]
        fx[it["effect"]] += 1
    coverage = total * 10000 // (state["cw"] * state["ch"])
    mean = total // count if count else 0
    median = ranking.median_area(ranking.sorted_areas(state))
    largest = ranking.max_area(state)
    line = "STATS count=%d area=%d coverage=%d mean=%d median=%d max=%d borders=%d fx0=%d fx1=%d fx2=%d fx3=%d" % (
        count, total, coverage, mean, median, largest, borders,
        fx[0], fx[1], fx[2], fx[3])
    return [line]


def fill_char(state, px, py):
    for it in state["items"]:
        if it["x"] <= px < it["x"] + it["w"] and it["y"] <= py < it["y"] + it["h"]:
            return it["id"][0].upper()
    return "."


def render(state):
    cw = state["cw"]
    ch = state["ch"]
    lines = ["EXPORT %d %d" % (cw, ch)]
    yy = 0
    while yy < ch:
        row = []
        xx = 0
        while xx < cw:
            row.append(fill_char(state, xx, yy))
            xx += 1
        lines.append("".join(row))
        yy += 1
    lines.append("END")
    return lines


def handle(state, toks):
    if not P.argc_is(toks, (1,)):
        return ["ERR E_SYNTAX"]
    if not state["ready"]:
        return ["ERR E_STATE"]
    return render(state)
