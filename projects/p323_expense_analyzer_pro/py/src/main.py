"""Command router and stdin-to-stdout execution loop."""

import sys

from parser import tokenize
from store import Store
import mutations
import query
import ranking
import analytics


def dispatch(store, tokens):
    """Map one tokenized command to its output lines."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "ADD":
        return [mutations.cmd_add(store, args)]
    if command == "UPDATE":
        return [mutations.cmd_update(store, args)]
    if command == "DEL":
        return [mutations.cmd_del(store, args)]
    if command == "BUDGET":
        return [mutations.cmd_budget(store, args)]
    if command == "LIST":
        return query.cmd_list(store, args)
    if command == "RANK":
        return ranking.cmd_rank(store, args)
    if command == "REPORT":
        if len(args) != 0:
            return ["ERR ARG_COUNT"]
        return analytics.cmd_report(store)
    if command == "UNDO":
        return [mutations.cmd_undo(store, args)]
    return ["ERR UNKNOWN " + command]


def run(lines):
    """Execute commands, ignoring blank lines, until QUIT or EOF."""
    store = Store()
    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if tokens[0].upper() == "QUIT":
            break
        for out in dispatch(store, tokens):
            print(out)


def main():
    """Entry point reading all commands from standard input."""
    run(sys.stdin.read().splitlines())


if __name__ == "__main__":
    main()
