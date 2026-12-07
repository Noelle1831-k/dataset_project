"""Stdin-to-stdout dispatcher for the workout planner protocol."""

import sys
import parser
import store
import mutations
import history
import query


def dispatch(state, tokens):
    command = tokens[0]
    if command == "INIT":
        return [mutations.init_planner(state, tokens)]
    if command == "ADD":
        return [mutations.add_exercise(state, tokens)]
    if command == "UPDATE":
        return [mutations.update_exercise(state, tokens)]
    if command == "REMOVE":
        return [mutations.remove_exercise(state, tokens)]
    if command == "LOG":
        return [mutations.log_session(state, tokens)]
    if command == "UNDO":
        if not state["ready"]:
            return ["ERR NO_INIT"]
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        undone = history.undo(state)
        if undone is None:
            return ["ERR NO_UNDO"]
        return ["OK UNDO %s %s" % undone]
    if command == "QUERY":
        return query.execute(state, tokens)
    return ["ERR UNKNOWN"]


def run():
    state = store.blank_state()
    for raw_line in sys.stdin:
        tokens = parser.split_line(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                return 0
            print("ERR SYNTAX")
            continue
        output = dispatch(state, tokens)
        for line in output:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
