"""Command router and stdin -> stdout execution loop for the utilizer."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store

QUIT_TOKEN = "__QUIT__"


def handle(store, journal, line):
    parts = parser.tokenize(line)
    if len(parts) == 0:
        return None
    command = parts[0]
    if command == "ADD":
        return mutations.add_room(store, journal, parts)
    if command == "OCC":
        return mutations.set_occupancy(store, journal, parts)
    if command == "DEL":
        return mutations.delete_room(store, journal, parts)
    if command == "UTIL":
        return query.scope_line(store, parts)
    if command == "OVER":
        return query.over_rooms(store, parts)
    if command == "ZONE":
        return query.zone_line(store, parts)
    if command == "RANK":
        return ranking.rank_line(store, parts)
    if command == "STATS":
        if len(parts) != 1:
            return "ERR ARG"
        return analytics.stats_line(store)
    if command == "UNDO":
        if len(parts) != 1:
            return "ERR ARG"
        return history.undo_line(journal, store)
    if command == "QUIT":
        return QUIT_TOKEN
    return "ERR CMD"


def run(lines, store, journal):
    replies = 0
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        result = handle(store, journal, line)
        if result is None:
            continue
        if result == QUIT_TOKEN:
            break
        print(result)
        replies += 1
    return replies


def main():
    store = Store()
    journal = history.History()
    run(sys.stdin, store, journal)
    return 0


if __name__ == "__main__":
    sys.exit(main())
