"""SafeScan stdin/stdout command router and execution loop."""

import sys

from parser import split_tokens
from store import Store
import mutations
import history
import query
import ranking
import analytics

HANDLERS = {
    "ADD": mutations.cmd_add,
    "SCAN": mutations.cmd_scan,
    "INTEGRITY": mutations.cmd_integrity,
    "SET": mutations.cmd_set,
    "DEL": mutations.cmd_del,
    "UNDO": history.undo,
    "SHOW": query.cmd_show,
    "LIST": query.cmd_list,
    "RANK": ranking.cmd_rank,
    "STATS": analytics.cmd_stats,
}


def handle(command, tokens, store):
    if command == "HIST":
        if len(tokens) != 0:
            return "ERR SYNTAX"
        return "HIST %d" % history.depth(store)
    handler = HANDLERS.get(command)
    if handler is None:
        return "ERR SYNTAX"
    return handler(tokens, store)


def run_loop(stream, sink):
    store = Store()
    for raw in stream:
        tokens = split_tokens(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command == "QUIT":
            return 0
        sink.write(handle(command, tokens[1:], store) + "\n")
    return 0


def main():
    return run_loop(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
