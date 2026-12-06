"""Command router and stdin -> stdout execution loop."""

import sys

from analytics import cmd_stats
from history import cmd_undo
from mutations import cmd_add, cmd_del, cmd_gen, cmd_upd
from parser import tokenize
from query import cmd_list, cmd_show
from store import new_store

HANDLERS = {
    "ADD": cmd_add,
    "UPD": cmd_upd,
    "DEL": cmd_del,
    "GEN": cmd_gen,
    "SHOW": cmd_show,
    "LIST": cmd_list,
    "STATS": cmd_stats,
    "UNDO": cmd_undo,
}


def execute(store, line):
    args = tokenize(line)
    if not args:
        return None
    command = args[0]
    handler = HANDLERS.get(command)
    if handler is None:
        return "ERR CMD"
    return handler(store, args)


def run(stream):
    store = new_store()
    outputs = []
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        if line == "QUIT":
            break
        result = execute(store, line)
        if result is not None:
            outputs.append(result)
    return outputs


def main():
    for line in run(sys.stdin):
        print(line)


if __name__ == "__main__":
    main()
