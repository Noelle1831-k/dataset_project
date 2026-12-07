"""stdin/stdout command router for the headless thumbnail studio."""

import sys
import parser
import store
import mutations
import history
import query
import analytics


def dispatch(state, tokens):
    command = tokens[0]
    if command == "CREATE":
        return mutations.cmd_create(state, tokens)
    if command == "ADD":
        return mutations.cmd_add(state, tokens)
    if command == "FILTER":
        return mutations.cmd_filter(state, tokens)
    if command == "REMOVE":
        return mutations.cmd_remove(state, tokens)
    if command == "EXPORT":
        return analytics.cmd_export(state, tokens)
    if command == "QUERY":
        return query.run_query(state, tokens)
    if command == "UNDO":
        return history.undo_command(state, tokens)
    return "ERR SYNTAX"


def run():
    state = store.new_state()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.split_line(line)
        if tokens[0] == "QUIT":
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            print("BYE")
            break
        result = dispatch(state, tokens)
        print(result)


if __name__ == "__main__":
    run()
