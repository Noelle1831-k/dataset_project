"""Command router and stdin -> stdout execution loop."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics

EXIT_WORDS = ("QUIT", "EXIT")


def dispatch(tokens, registry, undo_stack):
    """Route one tokenized command to its handler; returns output lines."""
    command = tokens[0]
    if command == "ADD":
        return mutations.add_snippet(registry, undo_stack, tokens)
    if command == "UPDATE":
        return mutations.update_snippet(registry, undo_stack, tokens)
    if command == "DEL":
        return mutations.delete_snippet(registry, undo_stack, tokens)
    if command == "COMPUTE":
        return mutations.compute_snippet(registry, tokens)
    if command == "TOP":
        return ranking.run_top(registry, tokens)
    if command == "QUERY":
        return query.run_query(registry, tokens)
    if command == "STATS":
        return analytics.run_stats(registry, tokens)
    if command == "UNDO":
        if not parser.need_args(tokens, 1):
            return ["ERR BAD_ARGS"]
        return [history.undo_last(registry, undo_stack)]
    return ["ERR UNKNOWN"]


def main():
    registry = store.new_store()
    undo_stack = history.History()
    for line in sys.stdin:
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] in EXIT_WORDS:
            break
        for response in dispatch(tokens, registry, undo_stack):
            print(response)
    return 0


if __name__ == "__main__":
    sys.exit(main())
