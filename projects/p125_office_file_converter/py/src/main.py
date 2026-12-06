"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import cmd_stats
from history import History, undo
from mutations import cmd_add, cmd_del, cmd_run, cmd_set
from parser import Err, tokenize
from query import cmd_list
from ranking import cmd_rank
from store import Store


def dispatch(store, hist, tokens):
    name = tokens[0].upper()
    args = tokens[1:]
    if name == "ADD":
        return cmd_add(store, hist, args)
    if name == "SET":
        return cmd_set(store, hist, args)
    if name == "RUN":
        return cmd_run(store, hist, args)
    if name == "DEL":
        return cmd_del(store, hist, args)
    if name == "UNDO":
        if len(args) != 0:
            raise Err("SYNTAX")
        return undo(store, hist)
    if name == "LIST":
        return cmd_list(store, args)
    if name == "RANK":
        return cmd_rank(store, args)
    if name == "STATS":
        return cmd_stats(store, args)
    raise Err("SYNTAX")


def emit(result):
    if isinstance(result, list):
        for line in result:
            print(line)
    else:
        print(result)


def run(lines):
    store = Store()
    hist = History()
    for raw in lines:
        text = raw.strip()
        if not text:
            continue
        tokens = tokenize(text)
        if tokens[0].upper() == "QUIT":
            return 0
        try:
            emit(dispatch(store, hist, tokens))
        except Err as err:
            print("ERR %s" % err.code)
    return 0


def main():
    data = sys.stdin.read()
    return run(data.splitlines())


if __name__ == "__main__":
    sys.exit(main())
