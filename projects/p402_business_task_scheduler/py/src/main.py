"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import query
import ranking
from parser import split_line
from store import new_store

HANDLERS = {
    "ADD": mutations.apply_add,
    "UPDATE": mutations.apply_update,
    "ASSIGN": mutations.apply_assign,
    "PROGRESS": mutations.apply_progress,
    "DEL": mutations.apply_del,
    "LIST": query.list_tasks,
    "RANK": ranking.rank,
    "SCHED": analytics.sched,
    "STATS": analytics.stats,
}


def dispatch(state, tokens):
    command = tokens[0].upper()
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [history.undo(state)]
    handler = HANDLERS.get(command)
    if handler is None:
        return ["ERR SYNTAX"]
    result = handler(state, tokens)
    if isinstance(result, str):
        return [result]
    return result


def run(lines):
    state = new_store()
    output = []
    for line in lines:
        tokens = split_line(line)
        if len(tokens) == 0:
            continue
        if tokens[0].upper() == "QUIT":
            if len(tokens) != 1:
                output.append("ERR SYNTAX")
                continue
            break
        output.extend(dispatch(state, tokens))
    return output


def main():
    lines = sys.stdin.read().splitlines()
    for line in run(lines):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
