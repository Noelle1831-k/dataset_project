"""Command router and stdin to stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import tokenize
from store import State


def dispatch(state, parts):
    command = parts[0]
    if command == "ADD_SITE":
        return mutations.cmd_add_site(state, parts)
    if command == "ADD_TRIP":
        return mutations.cmd_add_trip(state, parts)
    if command == "PLAN":
        return mutations.cmd_plan(state, parts)
    if command == "UNPLAN":
        return mutations.cmd_unplan(state, parts)
    if command == "RATE":
        return mutations.cmd_rate(state, parts)
    if command == "UNDO":
        if len(parts) != 1:
            return "ERR SYNTAX"
        return history.undo(state)
    if command == "QUERY":
        return query.cmd_query(state, parts)
    if command == "FIND":
        return query.cmd_find(state, parts)
    if command == "TOP":
        return ranking.cmd_top(state, parts)
    if command == "STATS":
        return analytics.cmd_stats(state, parts)
    return "ERR UNKNOWN"


def run(lines, state):
    output = []
    for line in lines:
        parts = tokenize(line)
        if not parts:
            continue
        if parts[0] == "QUIT":
            if len(parts) != 1:
                output.append("ERR SYNTAX")
                continue
            break
        output.append(dispatch(state, parts))
    return output


def main():
    state = State()
    lines = sys.stdin.read().splitlines()
    for line in run(lines, state):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
