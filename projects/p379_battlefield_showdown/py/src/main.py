"""stdin -> stdout command router for the battlefield simulation."""

import sys

import analytics
import history as histmod
import mutations
import query
import ranking
import store


def dispatch(tokens, arena, history):
    """Route one tokenized command to its handler and return output lines."""
    command = tokens[0].upper()
    if command == "INIT":
        return store.cmd_init(arena, history, tokens)
    if command == "ADD":
        return mutations.cmd_add(arena, history, tokens)
    if command == "ACT":
        return mutations.cmd_act(arena, history, tokens)
    if command == "STEP":
        return mutations.cmd_step(arena, history, tokens)
    if command == "UNDO":
        return histmod.cmd_undo(arena, history, tokens)
    if command == "LIST":
        return query.cmd_list(arena, tokens)
    if command == "RANK":
        return ranking.cmd_rank(arena, tokens)
    if command == "STATS":
        return analytics.cmd_stats(arena, tokens)
    if command == "STATE":
        return query.cmd_state(arena, tokens)
    return ["ERR SYNTAX"]


def main():
    arena = store.Arena()
    history = histmod.History()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        tokens = line.split()
        if tokens[0].upper() == "QUIT":
            break
        lines = dispatch(tokens, arena, history)
        for out in lines:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
