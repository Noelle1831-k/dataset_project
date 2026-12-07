"""NoteCloud command router and stdin/stdout execution loop."""

import sys

import analytics
import mutations
import query
import ranking
import store
from history import History


def dispatch(state, history, tokens):
    command = tokens[0]
    args = tokens[1:]
    if command == "NB":
        return mutations.cmd_nb(state, args)
    if command == "NOTE":
        return mutations.cmd_note(state, history, args)
    if command == "EDIT":
        return mutations.cmd_edit(state, history, args)
    if command == "DEL":
        return mutations.cmd_del(state, history, args)
    if command == "UNDO":
        return mutations.cmd_undo(state, history, args)
    if command == "SYNC":
        return mutations.cmd_sync(state, args)
    if command == "LIST":
        return query.cmd_list(state, args)
    if command == "TOP":
        return ranking.cmd_top(state, args)
    if command == "STATS":
        return analytics.cmd_stats(state, args)
    if command == "QUIT":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return None
    return ["ERR SYNTAX"]


def run(lines):
    state = store.Store()
    history = History()
    for raw in lines:
        tokens = raw.split()
        if not tokens:
            continue
        result = dispatch(state, history, tokens)
        if result is None:
            break
        for line in result:
            print(line)


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
