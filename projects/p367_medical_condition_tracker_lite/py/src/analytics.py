"""Aggregate statistics and fixed-order report formatting."""

from parser import parse_filter
from ranking import best_condition


def _empty_report():
    return [
        "TOTAL 0",
        "ACTIVE 0",
        "RESOLVED 0",
        "LOGS 0",
        "SEV_SUM 0",
        "SEV_MAX 0",
        "SEV_MIN 0",
        "SEV_MEAN 0",
        "DUR_SUM 0",
        "DUR_MEAN 0",
        "TOP - -",
    ]


def stats(store, history, tokens):
    if len(tokens) > 2:
        return ("ERR", ["ERR ARGS"])
    mode = "ALL"
    if len(tokens) == 2:
        mode = parse_filter(tokens[1])
        if mode is None:
            return ("ERR", ["ERR FILTER"])
    rows = store.selected(mode)
    if not rows:
        return ("OK", _empty_report())
    total = len(rows)
    active = 0
    resolved = 0
    logs = 0
    sev_sum = 0
    sev_max = 0
    sev_min = 10
    dur_sum = 0
    for cond in rows:
        if cond.status == "ACTIVE":
            active += 1
        else:
            resolved += 1
        logs += cond.log_count()
        sev_sum += cond.severity
        dur_sum += cond.duration
        if cond.severity > sev_max:
            sev_max = cond.severity
        if cond.severity < sev_min:
            sev_min = cond.severity
    sev_mean = sev_sum // total
    dur_mean = dur_sum // total
    top = best_condition(rows)
    lines = [
        "TOTAL " + str(total),
        "ACTIVE " + str(active),
        "RESOLVED " + str(resolved),
        "LOGS " + str(logs),
        "SEV_SUM " + str(sev_sum),
        "SEV_MAX " + str(sev_max),
        "SEV_MIN " + str(sev_min),
        "SEV_MEAN " + str(sev_mean),
        "DUR_SUM " + str(dur_sum),
        "DUR_MEAN " + str(dur_mean),
        "TOP " + str(top.id) + " " + top.name,
    ]
    return ("OK", lines)
