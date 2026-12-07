import sys

import analytics
import history
import mutations
import parser
import query
import store


def dispatch(state, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        mutations.cmd_add(state, args)
    elif command == "EDIT":
        mutations.cmd_edit(state, args)
    elif command == "REMOVE":
        mutations.cmd_remove(state, args)
    elif command == "LINK":
        mutations.cmd_link(state, args)
    elif command == "FLOW":
        query.cmd_flow(state, args)
    elif command == "STATS":
        analytics.cmd_stats(state, args)
    elif command == "UNDO":
        if len(args) != 0:
            print("ERR SYNTAX")
            return
        action = history.undo_last(state)
        if action is None:
            print("ERR NO_UNDO")
        else:
            print(f"UNDO {action}")
    else:
        print("ERR UNKNOWN")


def main():
    state = store.make_state()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if tokens is None:
            continue
        if tokens[0] == "QUIT":
            break
        dispatch(state, tokens)
    return 0


if __name__ == "__main__":
    sys.exit(main())
