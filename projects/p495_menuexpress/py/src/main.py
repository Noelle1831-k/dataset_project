"""Command router and the stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, hist, cmd, args):
    if cmd == "ADD_RESTAURANT":
        return mutations.cmd_add_restaurant(st, hist, args)
    if cmd == "ADD_DISH":
        return mutations.cmd_add_dish(st, hist, args)
    if cmd == "MENU_ADD":
        return mutations.cmd_menu_add(st, hist, args)
    if cmd == "MENU_DROP":
        return mutations.cmd_menu_drop(st, hist, args)
    if cmd == "MENU_SHOW":
        return query.cmd_menu_show(st, hist, args)
    if cmd == "SCHEDULE":
        return mutations.cmd_schedule(st, hist, args)
    if cmd == "RANK":
        return ranking.cmd_rank(st, hist, args)
    if cmd == "STATS":
        return analytics.cmd_stats(st, hist, args)
    if cmd == "UNDO":
        return history.cmd_undo(st, hist, args)
    return "ERR UNKNOWN_CMD"


def run(stream):
    st = store.new_state()
    hist = []
    for raw in stream:
        tokens = parser.split_tokens(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(st, hist, tokens[0], tokens[1:]))
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
