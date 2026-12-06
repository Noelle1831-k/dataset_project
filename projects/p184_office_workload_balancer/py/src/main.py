"""Line-protocol dispatcher for the Office Workload Balancer."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import split_line
from store import make_store


def dispatch(store, line):
    """Route one non-empty input line and return output lines or None for quit."""
    tokens = split_line(line)
    if len(tokens) == 0:
        return []
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "QUIT":
        return None
    if command == "ADD":
        return mutations.cmd_add(store, args)
    if command == "TASK":
        return mutations.cmd_task(store, args)
    if command == "SET":
        return mutations.cmd_set(store, args)
    if command == "AUTO":
        return mutations.cmd_auto(store, args)
    if command == "DONE":
        return mutations.cmd_done(store, args)
    if command == "DELETE":
        return mutations.cmd_delete(store, args)
    if command == "LIST":
        return query.cmd_list(store, args)
    if command == "TOP":
        return ranking.cmd_top(store, args)
    if command == "STATS":
        return analytics.cmd_stats(store, args)
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return history.undo_last(store)
    return ["ERR UNKNOWN"]


def run_stream(stream, out):
    """Consume lines until QUIT or EOF, writing every response immediately."""
    store = make_store()
    for raw in stream:
        responses = dispatch(store, raw)
        if responses is None:
            break
        for response in responses:
            out.write(response + "\n")
    return 0


def main():
    """Program entry point."""
    code = run_stream(sys.stdin, sys.stdout)
    return code


if __name__ == "__main__":
    raise SystemExit(main())
