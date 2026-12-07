"""Aggregate attendance statistics and calendar window reports."""

from parser import exact_arity, parse_int
from store import find_event, guest_list


def tally(event):
    counts = {"YES": 0, "NO": 0, "MAYBE": 0, "PENDING": 0}
    headcount = 0
    max_party = 0
    for guest in guest_list(event):
        state = guest["status"]
        counts[state] += 1
        if state == "YES":
            headcount += guest["party"]
            if guest["party"] > max_party:
                max_party = guest["party"]
    return counts, headcount, max_party


def safe_ratio(numerator, denominator, scale):
    if denominator <= 0:
        return 0
    return (numerator * scale) // denominator


def stats_line(event):
    counts, headcount, max_party = tally(event)
    invited = len(event["guests"])
    fill_bp = safe_ratio(headcount, event["capacity"], 10000)
    mean_bp = safe_ratio(headcount, counts["YES"], 100)
    overbook = 0
    if headcount > event["capacity"]:
        overbook = 1
    return "STATS %s %d %d %d %d %d %d %d %d %d %d" % (
        event["id"],
        invited,
        counts["YES"],
        counts["NO"],
        counts["MAYBE"],
        counts["PENDING"],
        headcount,
        fill_bp,
        mean_bp,
        max_party,
        overbook,
    )


def handle_stats(state, parts):
    if not exact_arity(parts, 2):
        return ["ERR ARITY"]
    event = find_event(state, parts[1])
    if event is None:
        return ["ERR NO_EVENT"]
    return [stats_line(event)]


def handle_cal(state, parts):
    if not exact_arity(parts, 3):
        return ["ERR ARITY"]
    low = parse_int(parts[1], 0, 1000000)
    high = parse_int(parts[2], 0, 1000000)
    if low is None or high is None:
        return ["ERR BAD_TIME"]
    if low > high:
        return ["ERR BAD_RANGE"]
    picked = []
    for eid in state["events"]:
        event = state["events"][eid]
        if event["start"] >= low and event["start"] <= high:
            picked.append(event)
    picked.sort(key=lambda e: (e["start"], e["id"]))
    lines = ["CAL %d" % len(picked)]
    for event in picked:
        counts, headcount, max_party = tally(event)
        lines.append(
            "%s %d %s %d %d %d"
            % (event["id"], event["start"], event["name"], event["capacity"], counts["YES"], headcount)
        )
    return lines
