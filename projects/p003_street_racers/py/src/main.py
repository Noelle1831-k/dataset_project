"""Street Racers CLI entry point: stdin -> stdout command router."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def describe_state(race, hist):
    line = "STATE track=%d cars=%d tick=%d actions=%d undo=%d heat_limit=%d" % (
        race.track_len, len(race.cars), race.tick, race.actions, hist.size(),
        race.heat_limit)
    return line


def run_mutation(race, hist, handler, parts):
    hist.record(race)
    lines, err = handler(race, parts)
    if err is not None:
        hist.discard()
    return lines, err


def dispatch(race, hist, parts):
    cmd = parts[0]
    if cmd == "INIT":
        lines, err = mutations.handle_init(race, parts)
        if err is None:
            hist.clear()
        return lines, err
    if cmd == "ADD":
        return run_mutation(race, hist, mutations.handle_add, parts)
    if cmd == "MOVE":
        return run_mutation(race, hist, mutations.handle_move, parts)
    if cmd == "UNDO":
        return history.handle_undo(race, hist, parts)
    if cmd == "RANK":
        return ranking.handle_rank(race, parts)
    if cmd == "QUERY":
        return query.handle_query(race, parts)
    if cmd == "EVAL":
        return analytics.handle_eval(race, parts)
    if cmd == "STATS":
        return analytics.handle_stats(race, parts)
    if cmd == "STATE":
        if not race.initialized:
            return [], "ERR STATE"
        if len(parts) != 1:
            return [], "ERR ARG"
        return [describe_state(race, hist)], None
    return [], "ERR CMD"


def main():
    race = store.Race()
    hist = history.History()
    data = sys.stdin.read()
    for raw in data.splitlines():
        parts = parser.tokenize(raw)
        if not parts:
            continue
        if parts[0] == "QUIT":
            break
        lines, err = dispatch(race, hist, parts)
        if err is not None:
            print(err)
            continue
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
