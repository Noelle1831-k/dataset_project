#!/usr/bin/env python3
"""stdin -> stdout dispatcher for the office task efficiency tracker."""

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


def run_mutation(store_obj, hist, verb, args):
    hist.record(store_obj)
    err, lines = mutations.apply_mutation(store_obj, verb, args)
    if err is not None:
        hist.discard()
        return ["ERR " + err]
    return lines


def execute(store_obj, hist, line):
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return []
    verb = tokens[0].upper()
    args = tokens[1:]
    if verb == "ADD" or verb == "LOG" or verb == "DONE" or verb == "DEL":
        return run_mutation(store_obj, hist, verb, args)
    if verb == "UNDO":
        if len(args) != 0:
            return ["ERR ARG"]
        remaining = hist.undo(store_obj)
        if remaining is None:
            return ["ERR EMPTY"]
        return ["OK UNDO " + str(remaining)]
    if verb == "LIST":
        err, lines = query.run_list(store_obj, args)
    elif verb == "RANK":
        err, lines = ranking.run_rank(store_obj, args)
    elif verb == "STATS":
        err, lines = analytics.run_stats(store_obj, args)
    elif verb == "PLAN":
        err, lines = analytics.run_plan(store_obj, args)
    else:
        return ["ERR CMD"]
    if err is not None:
        return ["ERR " + err]
    return lines


def main():
    store_obj = store.Store()
    hist = history.History()
    for raw in sys.stdin:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = parser.tokenize(line)
        if len(tokens) > 0 and tokens[0].upper() == "QUIT":
            break
        try:
            lines = execute(store_obj, hist, line)
        except Exception:
            lines = ["ERR CMD"]
        for out in lines:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
