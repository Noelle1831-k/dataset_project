"""stdin -> stdout dispatcher for the Code Collaboration Manager engine."""

import sys

import analytics
import history
import mutations
import parser as ps
import query
import ranking
import store as st_mod

ROUTES = {
    "DEV": mutations.handle_dev,
    "FILE": mutations.handle_file,
    "OPEN": mutations.handle_open,
    "EDIT": mutations.handle_edit,
    "COMMIT": mutations.handle_commit,
    "UNDO": history.undo,
    "QUERY": query.handle_query,
    "FIND": query.handle_find,
    "REVIEW": ranking.handle_review,
    "TOP": ranking.handle_top,
    "STATS": analytics.handle_stats,
}


def dispatch(store, line):
    tokens = ps.tokenize(line)
    if not tokens:
        return None
    handler = ROUTES.get(tokens[0])
    if handler is None:
        return "ERR SYNTAX"
    return handler(store, tokens)


def run(stream):
    store = st_mod.Store()
    for raw in stream:
        tokens = ps.tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        result = dispatch(store, raw)
        if result is None:
            continue
        print(result)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
