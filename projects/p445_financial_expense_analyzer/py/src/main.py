"""CLI entry point: stdin line loop and command dispatch table."""

import sys

from store import Store
import mutations
import history
import query
import analytics
import parser


def dispatch(store, hist, tokens):
    """Route one tokenized command; always returns printable lines."""
    cmd = tokens[0]
    if cmd == "ADD":
        return mutations.add_expense(store, hist, tokens)
    if cmd == "UPD":
        return mutations.update_expense(store, hist, tokens)
    if cmd == "DEL":
        return mutations.delete_expense(store, hist, tokens)
    if cmd == "BUDGET":
        return mutations.set_budget(store, hist, tokens)
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return history.undo(store, hist)
    if cmd == "LIST":
        return query.list_category(store, tokens)
    if cmd == "TOP":
        return query.top_expenses(store, tokens)
    if cmd == "REPORT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return analytics.report(store)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return analytics.stats(store)
    return ["ERR SYNTAX"]


def run(stream, out):
    store = Store()
    hist = []
    for raw in stream:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        lines = dispatch(store, hist, tokens)
        for line in lines:
            out.write(line + "\n")


def main():
    run(sys.stdin, sys.stdout)
    sys.stdout.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
