"""Read-only filtering, range scans and listing predicates."""

from parser import parse_bounded
import store


def query_team_score(state, name):
    side = store.side_for_name(state, name)
    if side < 0:
        return ["ERR QUERY_TEAM"]
    total = store.team_score(state, side)
    count = store.team_events(state, side)
    return [
        "OK QUERY team=%s score=%d events=%d"
        % (store.team_name(state, side), total, count)
    ]


def query_last(state):
    event = store.last_event(state)
    if event is None:
        return ["OK QUERY none"]
    side = event["side"]
    return [
        "OK QUERY team=%s points=%d tick=%d seq=%d"
        % (store.team_name(state, side), event["points"], event["tick"], event["seq"])
    ]


def query_range(state, args):
    if len(args) < 3:
        return ["ERR QUERY_ARGS"]
    low = parse_bounded(args[1], 0, state["period"])
    high = parse_bounded(args[2], 0, state["period"])
    if low is None or high is None or low > high:
        return ["ERR QUERY_RANGE"]
    hits = []
    total = 0
    for event in state["events"]:
        if event["tick"] < low or event["tick"] > high:
            continue
        hits.append(event)
        total += event["points"]
    lines = ["OK QUERY n=%d pts=%d" % (len(hits), total)]
    for event in hits:
        lines.append(
            "EV %d %s %d %d"
            % (
                event["seq"],
                store.team_name(state, event["side"]),
                event["points"],
                event["tick"],
            )
        )
    return lines


def query_total(state):
    home = store.team_score(state, store.HOME)
    away = store.team_score(state, store.AWAY)
    return ["OK QUERY home=%d away=%d diff=%d" % (home, away, home - away)]


def handle_query(state, args):
    if not state["active"]:
        return ["ERR STATE"]
    if len(args) < 2:
        return ["ERR QUERY_ARGS"]
    what = args[1].upper()
    rest = args[2:]
    if what == "SCORE":
        if len(rest) != 1:
            return ["ERR QUERY_ARGS"]
        return query_team_score(state, rest[0])
    if what == "LAST":
        if len(rest) != 0:
            return ["ERR QUERY_ARGS"]
        return query_last(state)
    if what == "RANGE":
        return query_range(state, args)
    if what == "TOTAL":
        if len(rest) != 0:
            return ["ERR QUERY_ARGS"]
        return query_total(state)
    return ["ERR QUERY_ARGS"]
