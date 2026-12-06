"""Aggregate statistics, integer medians and report formatting."""

import parser
import store


def average(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def total_threat(state):
    total = 0
    for enemy in store.alive_enemies(state):
        total += 2 * enemy["hp"] + enemy["value"]
    return total


def stat_line(state):
    alive = store.alive_enemies(state)
    hps = [enemy["hp"] for enemy in alive]
    line = "STATS tick={} score={} credits={} kills={} hull={} fuel={} level={} alive={} threat={} avg_hp={} med_hp={} collisions={}"
    return line.format(
        state["tick"],
        state["score"],
        state["credits"],
        state["kills"],
        state["hull"],
        state["fuel"],
        state["level"],
        len(alive),
        total_threat(state),
        average(hps),
        median(hps),
        state["collisions"],
    )


def state_line(state):
    status = "DESTROYED" if state["over"] else "ACTIVE"
    line = "STATE tick={} pos={},{} hull={} fuel={} level={} score={} credits={} kills={} alive={} collisions={} status={}"
    return line.format(
        state["tick"],
        state["px"],
        state["py"],
        state["hull"],
        state["fuel"],
        state["level"],
        state["score"],
        state["credits"],
        state["kills"],
        store.count_alive(state),
        state["collisions"],
        status,
    )


def op_stats(state):
    if state["width"] == 0:
        return parser.fail("NO_INIT")
    return stat_line(state)


def op_state(state):
    if state["width"] == 0:
        return parser.fail("NO_INIT")
    return state_line(state)
