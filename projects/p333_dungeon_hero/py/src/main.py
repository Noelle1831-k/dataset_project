"""Command router and the stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import store


def handle_init(state, args):
    if len(args) != 4:
        return "ERR BAD_CMD"
    maxhp = parser.in_range(args[0], 1, 9999)
    atk = parser.in_range(args[1], 1, 999)
    defense = parser.in_range(args[2], 0, 999)
    potions = parser.in_range(args[3], 0, 99)
    if maxhp is None or atk is None or defense is None or potions is None:
        return "ERR BAD_ARG"
    state["hero"] = store.new_hero(maxhp, atk, defense, potions)
    state["rooms"] = {}
    state["history"] = []
    line = "OK INIT hp=" + str(maxhp) + " atk=" + str(atk)
    return line + " def=" + str(defense) + " potions=" + str(potions)


def handle_undo(state, args):
    if state["hero"] is None:
        return "ERR NO_INIT"
    if len(args) > 1:
        return "ERR BAD_CMD"
    steps = 1
    if len(args) == 1:
        steps = parser.in_range(args[0], 1, 1000)
        if steps is None:
            return "ERR BAD_ARG"
    actual = history.undo(state, steps)
    if actual == 0:
        return "ERR NO_UNDO"
    return "OK UNDO " + str(actual) + " undoable=" + str(history.depth(state))


def dispatch(state, command, args):
    if command == "INIT":
        return handle_init(state, args)
    if command == "ROOM":
        return mutations.run_room(state, args)
    if command == "MOVE":
        if state["hero"] is None:
            return "ERR NO_INIT"
        return mutations.move(state, args)
    if command == "FIGHT":
        if state["hero"] is None:
            return "ERR NO_INIT"
        return mutations.fight(state, args)
    if command == "UNDO":
        return handle_undo(state, args)
    if command == "QUERY":
        return query.run_query(state, args)
    if command == "STATS":
        if state["hero"] is None:
            return "ERR NO_INIT"
        if len(args) != 0:
            return "ERR BAD_CMD"
        return analytics.stats_line(state)
    return "ERR BAD_CMD"


def run(stream):
    state = store.new_state()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        words = parser.tokens(line)
        if not words:
            continue
        command = parser.upper(words[0])
        if command == "QUIT":
            break
        print(dispatch(state, command, words[1:]))
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
