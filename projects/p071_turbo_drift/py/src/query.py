"""Inclusive event-range filtering."""

from parser import parse_int


def cmd_query(tokens, store):
    if not store.ready:
        return ["ERR NO_INIT"]
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    low = parse_int(tokens[1])
    high = parse_int(tokens[2])
    if low is None or high is None or low < 0 or high < 0:
        return ["ERR ARG"]
    if low > high:
        return ["ERR RANGE"]
    lines = []
    total = 0
    peak = 0
    for event in store.events:
        if event["seq"] < low or event["seq"] > high:
            continue
        lines.append("EVT seq=%d car=%s speed=%d angle=%d ticks=%d gain=%d end=%d" % (
            event["seq"], event["car"], event["speed"], event["angle"],
            event["ticks"], event["gain"], event["end"]))
        total += event["gain"]
        if event["gain"] > peak:
            peak = event["gain"]
    lines.append("QUERY count=%d sum=%d max=%d" % (len(lines), total, peak))
    return lines
