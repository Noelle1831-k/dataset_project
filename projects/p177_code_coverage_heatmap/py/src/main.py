"""Command router and stdin/stdout execution loop."""

import sys

import mutations
import query
import ranking
import analytics
import history as journal
from parser import parse_command, expect_args
from store import Store, parse_positive


def dispatch(store, history, command, args):
    if command == "ADD":
        return mutations.handle_add(store, history, args)
    if command == "UPD":
        return mutations.handle_upd(store, history, args)
    if command == "DEL":
        return mutations.handle_del(store, history, args)
    if command == "LIST":
        return query.handle_list(store, args)
    if command == "RANK":
        return ranking.handle_rank(store, args)
    if command == "STATS":
        return analytics.handle_stats(store, args)
    if command == "HEAT":
        return analytics.handle_heat(store, args)
    if command == "UNDO":
        if not expect_args(args, 1, 1):
            return ["ERR SYNTAX"]
        count = parse_positive(args[0])
        if count < 0:
            return ["ERR ARG"]
        applied = journal.undo(store, history, count)
        return ["OK UNDO " + str(applied)]
    return ["ERR SYNTAX"]


def run(stream):
    store = Store()
    history = []
    for raw in stream:
        line = raw.rstrip("\n")
        command, args = parse_command(line)
        if command == "":
            continue
        if command == "QUIT":
            break
        lines = dispatch(store, history, command, args)
        for text in lines:
            print(text)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
