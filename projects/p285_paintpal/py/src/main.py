#!/usr/bin/env python3
"""PaintPal stdin/stdout command router."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import analytics
import history
import mutations
import parser
import query
import store as store_mod


def command_new(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    width, err = parser.int_in(args[0], 1, 10000)
    if err:
        return [err]
    height, err = parser.int_in(args[1], 1, 10000)
    if err:
        return [err]
    store_mod.reset_canvas(store, width, height)
    return ["OK NEW " + str(width) + " " + str(height)]


def dispatch(store, line):
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    command = tokens[0]
    args = tokens[1:]
    if command == "NEW":
        return command_new(store, args)
    if not store["ready"]:
        return ["ERR CANVAS"]
    if command == "STROKE":
        return mutations.add_stroke(store, args)
    if command == "MODIFY":
        return mutations.modify_stroke(store, args)
    if command == "DELETE":
        return mutations.delete_stroke(store, args)
    if command == "UNDO":
        if args:
            return ["ERR SYNTAX"]
        return history.undo(store)
    if command == "QUERY":
        return query.handle_query(store, args)
    if command == "STATS":
        if args:
            return ["ERR SYNTAX"]
        return analytics.compute_stats(store)
    return ["ERR UNKNOWN"]


def main():
    state = store_mod.new_store()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        if line.split()[0] == "QUIT":
            break
        for output in dispatch(state, line):
            print(output)


if __name__ == "__main__":
    main()
