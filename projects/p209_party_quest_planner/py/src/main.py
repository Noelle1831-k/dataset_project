"""Command router and stdin-to-stdout execution loop."""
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


def dispatch(state, hist, tokens):
    command = tokens[0].upper()
    if command == "INIT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        state.reset()
        hist.stack.clear()
        return ["OK INIT"]
    if command == "MEMBER":
        return mutations.cmd_member(state, hist, tokens)
    if command == "QUEST":
        return mutations.cmd_quest(state, hist, tokens)
    if command == "ASSIGN":
        return mutations.cmd_assign(state, hist, tokens)
    if command == "TICK":
        return mutations.cmd_tick(state, hist, tokens)
    if command == "EVAL":
        return ranking.cmd_eval(state, hist, tokens)
    if command == "LIST":
        return query.cmd_list(state, hist, tokens)
    if command == "RANK":
        return ranking.cmd_rank(state, hist, tokens)
    if command == "STATS":
        return analytics.cmd_stats(state, hist, tokens)
    if command == "UNDO":
        return history.cmd_undo(state, hist, tokens)
    return ["ERR SYNTAX"]


def run():
    state = store.State()
    hist = history.History()
    data = sys.stdin.read()
    for raw in data.splitlines():
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() == "QUIT":
            break
        lines = dispatch(state, hist, tokens)
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
