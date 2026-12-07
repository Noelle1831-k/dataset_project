"""CLI entry point: stdin line loop and command dispatch."""

import sys

from parser import split_line
from store import Store
from history import Journal, undo
from mutations import cmd_file, cmd_test, cmd_drop
from query import coverage_report, gap_report
from ranking import rank_report


def handle(store, journal, tokens):
    """Route one tokenized command and return the lines to print."""
    verb = tokens[0]
    args = tokens[1:]
    if verb == "FILE":
        return [cmd_file(store, journal, args)]
    if verb == "TEST":
        return [cmd_test(store, journal, args)]
    if verb == "DROP":
        return [cmd_drop(store, journal, args)]
    if verb == "UNDO":
        if len(args) != 0:
            return ["ERR ARGS"]
        return [undo(store, journal)]
    if verb == "COVERAGE":
        return coverage_report(store, args)
    if verb == "GAPS":
        return gap_report(store, args)
    if verb == "RANK":
        return rank_report(store, args)
    return ["ERR CMD"]


def main():
    store = Store()
    journal = Journal()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for line in handle(store, journal, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
