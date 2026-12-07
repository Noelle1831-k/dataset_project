"""Stdin-to-stdout command router for the build time estimator."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as store_mod


def dispatch(store, hist, tokens):
    """Route one tokenized command and return its protocol output line."""
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return mutations.cmd_add(store, hist, args)
    if command == "SET":
        return mutations.cmd_set(store, hist, args)
    if command == "DEL":
        return mutations.cmd_del(store, hist, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR ARG"
        return history.cmd_undo(store, hist)
    if command == "EST":
        return analytics.cmd_est(store, args)
    if command == "RANK":
        return ranking.cmd_rank(store, args)
    if command == "STATS":
        return analytics.cmd_stats(store, args)
    return "ERR COMMAND"


def main():
    """Read all lines, ignore blanks, and stop cleanly at QUIT or EOF."""
    store = store_mod.init_store()
    hist = history.init_history()
    for raw_line in sys.stdin:
        tokens = parser.tokenize(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        output = dispatch(store, hist, tokens)
        if output:
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
