"""stdin-to-stdout command dispatcher for TimeScheduler."""

import sys

import analytics
import history
import mutations
import parser
import ranking
from store import create_state


def undo_command(state, tokens):
    if len(tokens) != 1:
        return ["ERR ARG"]
    command = history.undo(state)
    if command is None:
        return ["ERR EMPTY"]
    return ["OK UNDO " + command]


def dispatch(state, line):
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return []
    command = tokens[0]
    if command == "ADD":
        return mutations.add_task(state, tokens)
    if command == "UPDATE":
        return mutations.update_task(state, tokens)
    if command == "DELETE":
        return mutations.delete_task(state, tokens)
    if command == "COMPLETE":
        return mutations.complete_task(state, tokens)
    if command == "PLAN":
        return mutations.plan_day(state, tokens)
    if command == "RANK":
        return ranking.rank_command(state, tokens)
    if command == "STATS":
        return analytics.stats_command(state, tokens)
    if command == "UNDO":
        return undo_command(state, tokens)
    if command == "QUIT":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return None
    return ["ERR UNKNOWN_CMD"]


def run():
    state = create_state()
    for raw in sys.stdin:
        line = raw.rstrip("\n\r")
        try:
            output = dispatch(state, line)
        except Exception:
            output = ["ERR INTERNAL"]
        if output is None:
            return 0
        for text in output:
            print(text)
    return 0


if __name__ == "__main__":
    sys.exit(run())
