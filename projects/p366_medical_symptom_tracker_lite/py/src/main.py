"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store

TOKEN_COUNTS = {
    "ADD": 6,
    "UPDATE": 4,
    "DEL": 2,
    "UNDO": 1,
    "LIST": 2,
    "RANK": 2,
    "STATS": 1,
    "TREND": 3,
}


def create_context():
    return {
        "store": store.create_store(),
        "history": history.create_history(),
    }


def dispatch(ctx, toks):
    """Route one tokenised command to its handler, never raising."""
    command = toks[0]
    if command not in TOKEN_COUNTS:
        return ["ERR UNKNOWN_CMD"]
    if len(toks) != TOKEN_COUNTS[command]:
        return ["ERR SYNTAX"]
    if command == "ADD":
        return mutations.handle_add(ctx, toks)
    if command == "UPDATE":
        return mutations.handle_update(ctx, toks)
    if command == "DEL":
        return mutations.handle_del(ctx, toks)
    if command == "UNDO":
        return history.undo(ctx)
    if command == "LIST":
        return query.handle_list(ctx, toks)
    if command == "RANK":
        return ranking.handle_rank(ctx, toks)
    if command == "STATS":
        return analytics.handle_stats(ctx)
    return analytics.handle_trend(ctx, toks)


def main():
    ctx = create_context()
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        toks = parser.tokenize(line)
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        for row in dispatch(ctx, toks):
            print(row)
    return 0


if __name__ == "__main__":
    sys.exit(main())
