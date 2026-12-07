"""stdin -> stdout command loop for the data converter engine."""
import sys

import analytics
import history
import mutations
import query
import ranking
import store
from parser import tokenize

HANDLERS = {
    "DS": mutations.cmd_ds,
    "COL": mutations.cmd_col,
    "ROW": mutations.cmd_row,
    "SET": mutations.cmd_set,
    "DELROW": mutations.cmd_delrow,
    "CONV": query.cmd_conv,
    "SORT": ranking.cmd_sort,
    "TOP": ranking.cmd_top,
    "STAT": analytics.cmd_stat,
    "UNDO": history.cmd_undo,
}


def dispatch(state, tokens):
    handler = HANDLERS.get(tokens[0])
    if handler is None:
        return "ERR SYNTAX"
    return handler(state, tokens[1:])


def main():
    state = store.new_store()
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        print(dispatch(state, tokens))
    return 0


if __name__ == "__main__":
    sys.exit(main())
