"""Command router and stdin-to-stdout execution loop for the planner."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

ROUTES = {
    "LIST_ADD": mutations.handle_list_add,
    "ITEM_ADD": mutations.handle_item_add,
    "ITEM_UPDATE": mutations.handle_item_update,
    "ITEM_REMOVE": mutations.handle_item_remove,
    "CHECK": mutations.handle_check,
    "UNDO": None,
    "ROUTE": query.handle_route,
    "TOTAL": analytics.handle_total,
    "TOP": ranking.handle_top,
    "STATS": analytics.handle_stats,
    "FILTER": query.handle_filter,
}


def dispatch(tokens):
    """Route one tokenized line to its handler with arity checking."""
    name = tokens[0]
    if name == "UNDO":
        if len(tokens) != 1:
            print("ERR ARG")
            return
        history.undo()
        return
    handler = ROUTES.get(name)
    if handler is None:
        print("ERR UNKNOWN")
        return
    handler(tokens)


def main():
    store.reset()
    history.reset()
    for raw in sys.stdin:
        tokens = parser.split_ws(raw)
        if not tokens:
            continue
        if len(tokens) > parser.MAX_TOKENS:
            print("ERR ARG")
            continue
        if tokens[0] == "QUIT":
            break
        dispatch(tokens)
    return 0


if __name__ == "__main__":
    sys.exit(main())
