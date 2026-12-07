"""Incremental stdin-to-stdout command loop for Racing Challenge."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def handle(garage, tokens):
    name = tokens[0]
    if name == "INIT":
        return mutations.do_init(garage, tokens)
    if name == "ADD":
        return mutations.do_add(garage, tokens)
    if name == "TUNE":
        return mutations.do_tune(garage, tokens)
    if name == "BOOST":
        return mutations.do_boost(garage, tokens)
    if name == "RUN":
        return mutations.do_run(garage, tokens)
    if name == "DROP":
        return mutations.do_drop(garage, tokens)
    if name == "UNDO":
        if len(tokens) != 1:
            return "ERR SYNTAX"
        return history.undo(garage)
    if name == "QUERY":
        return query.do_query(garage, tokens)
    if name == "RANK":
        return ranking.do_rank(garage, tokens)
    if name == "STATS":
        return analytics.do_stats(garage, tokens)
    return "ERR UNKNOWN"


def run_stream(lines):
    garage = store.new_garage()
    for line in lines:
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        print(handle(garage, tokens))


def main():
    lines = sys.stdin.read().splitlines()
    run_stream(lines)
    return 0


if __name__ == "__main__":
    sys.exit(main())
