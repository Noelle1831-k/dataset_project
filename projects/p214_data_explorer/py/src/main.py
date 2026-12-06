"""Command router and stdin -> stdout execution loop for the explorer."""

import sys

import analytics
import mutations
import query
import ranking
from history import History
from parser import ERR_NO_HISTORY, ERR_SYNTAX, ERR_UNKNOWN_CMD, fail, split_line
from store import Store


def handle_undo(store, hist, args):
    if len(args) != 0:
        fail(ERR_SYNTAX)
        return
    label = hist.undo(store)
    if label is None:
        fail(ERR_NO_HISTORY)
        return
    print("OK UNDO " + label)


ROUTES = {
    "CREATE": mutations.handle_create,
    "INSERT": mutations.handle_insert,
    "UPDATE": mutations.handle_update,
    "DELETE": mutations.handle_delete,
    "FILTER": query.handle_filter,
    "SORT": query.handle_sort,
    "GROUP": analytics.handle_group,
    "STATS": analytics.handle_stats,
    "TOP": ranking.handle_top,
    "TABLES": query.handle_tables,
    "UNDO": handle_undo,
}


def dispatch(store, hist, tokens):
    command = tokens[0]
    handler = ROUTES.get(command)
    if handler is None:
        fail(ERR_UNKNOWN_CMD)
        return
    handler(store, hist, tokens[1:])


def run(lines, store, hist):
    for raw in lines:
        tokens = split_line(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) > 1:
                fail(ERR_SYNTAX)
            break
        dispatch(store, hist, tokens)


def main():
    store = Store()
    hist = History()
    run(sys.stdin, store, hist)
    return 0


if __name__ == "__main__":
    sys.exit(main())
