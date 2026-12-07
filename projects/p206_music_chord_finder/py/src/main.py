#!/usr/bin/env python3
"""stdin/stdout command router for the symbolic chord finder."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, parts):
    command = parts[0].upper()
    args = parts[1:]
    if command == "SONG":
        return mutations.cmd_song(state, args)
    if command == "ADD":
        return mutations.cmd_add(state, args)
    if command == "DEL":
        return mutations.cmd_del(state, args)
    if command == "UNDO":
        return history.cmd_undo(state, args)
    if command == "QUERY":
        return query.cmd_query(state, args)
    if command == "DETECT":
        return ranking.cmd_detect(state, args)
    if command == "STATS":
        return analytics.cmd_stats(state, args)
    return "ERR UNKNOWN_CMD"


def run(text):
    state = store.create_store()
    for line in text.splitlines():
        parts = parser.tokenize(line)
        if not parts:
            continue
        if parts[0].upper() == "QUIT":
            break
        print(dispatch(state, parts))


def main():
    run(sys.stdin.read())


if __name__ == "__main__":
    main()
