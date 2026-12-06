"""Line-protocol CLI router for the Data Anomaly Tracker."""
import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def execute(state, line):
    parts = parser.tokenize(line)
    if parts is None:
        return None
    command = parts[0].upper()
    if command == "QUIT":
        return None
    if command == "SERIES":
        return mutations.create_series(state, parts)
    if command == "DELETE":
        return mutations.delete_series(state, parts)
    if command == "OBSERVE":
        return mutations.observe(state, parts)
    if command == "ANALYZE":
        return mutations.analyze(state, parts)
    if command == "ACK":
        return mutations.acknowledge(state, parts)
    if command == "QUERY":
        return route_query(state, parts)
    if command == "RANK":
        return ranking.rank_series(state, parts)
    if command == "STATS":
        return analytics.global_stats(state) if len(parts) == 1 else "ERR SYNTAX"
    if command == "UNDO":
        return history.undo(state) if len(parts) == 1 else "ERR SYNTAX"
    return "ERR UNKNOWN"


def route_query(state, parts):
    if len(parts) != 4 or not parser.valid_id(parts[1]):
        return "ERR ARG" if len(parts) == 4 else "ERR SYNTAX"
    bounds = parser.parse_bounds(parts, 2)
    if bounds is None:
        return "ERR ARG"
    series = state["series"].get(parts[1])
    if series is None:
        return "ERR NOT_FOUND"
    return query.query_range(state, series, bounds[0], bounds[1])


def main():
    state = store.new_state()
    for line in sys.stdin:
        if line.strip() == "":
            continue
        result = execute(state, line)
        if result is not None:
            print(result)
        if line.strip().upper() == "QUIT":
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
