"""Command router and the stdin -> stdout execution loop."""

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

HANDLERS = {
    "SUITE": mutations.cmd_suite,
    "CASE": mutations.cmd_case,
    "UPDATE": mutations.cmd_update,
    "DEL": mutations.cmd_del,
    "UNDO": history.cmd_undo,
    "QUERY": query.cmd_query,
    "SCHEDULE": ranking.cmd_schedule,
    "RANK": ranking.cmd_rank,
    "STATS": analytics.cmd_stats,
}


def dispatch(state, hist, tokens):
    verb = parser.command_name(tokens[0])
    handler = HANDLERS.get(verb)
    if handler is None:
        return ["ERR CMD"]
    try:
        return handler(state, hist, tokens)
    except (ValueError, KeyError, TypeError):
        return ["ERR ARG"]


def run(stream):
    state = store.Store()
    hist = []
    for raw in stream:
        tokens = parser.split_line(raw)
        if len(tokens) == 0:
            continue
        if parser.command_name(tokens[0]) == "QUIT":
            break
        for line in dispatch(state, hist, tokens):
            print(line)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
