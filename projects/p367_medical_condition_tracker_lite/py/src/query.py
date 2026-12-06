"""Filtered listing and per-condition trend scans."""

from parser import parse_positive, parse_filter, parse_int


def _fmt_row(cond):
    return " ".join([
        str(cond.id),
        cond.name,
        str(cond.severity),
        str(cond.duration),
        cond.status,
        str(cond.log_count()),
    ])


def list_conditions(store, history, tokens):
    mode = "ACTIVE"
    if len(tokens) > 2:
        return ("ERR", ["ERR ARGS"])
    if len(tokens) == 2:
        mode = parse_filter(tokens[1])
        if mode is None:
            return ("ERR", ["ERR ARGS"])
    rows = store.selected(mode)
    lines = []
    for cond in rows:
        lines.append(_fmt_row(cond))
    lines.append("COUNT " + str(len(rows)))
    return ("OK", lines)


def trend(store, history, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return ("ERR", ["ERR ARGS"])
    cid = parse_positive(tokens[1])
    if cid is None:
        return ("ERR", ["ERR ID"])
    cond = store.get(cid)
    if cond is None:
        return ("ERR", ["ERR ID"])
    window = 10
    if len(tokens) == 3:
        window = parse_int(tokens[2], 1, 100)
        if window is None:
            return ("ERR", ["ERR RANGE"])
    logs = cond.logs
    start = 0
    if len(logs) > window:
        start = len(logs) - window
    series = []
    idx = start
    while idx < len(logs):
        series.append(logs[idx][0])
        idx += 1
    lines = []
    pos = 1
    for value in series:
        lines.append(str(pos) + " " + str(value))
        pos += 1
    delta = 0
    direction = "flat"
    if len(series) >= 1:
        delta = series[-1] - series[0]
        if delta > 0:
            direction = "up"
        elif delta < 0:
            direction = "down"
    lines.append("DELTA " + str(delta))
    lines.append("DIR " + direction)
    return ("OK", lines)
