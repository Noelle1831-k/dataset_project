"""Command router and the stdin -> stdout execution loop."""

import sys

import parser
import store
import mutations
import history
import query
import ranking
import analytics

EXIT_COMMANDS = ("QUIT", "EOF")


def dispatch(store_state, tokens):
    """Route a tokenized command; returns output lines or None to stop."""
    command = tokens[0]
    if command in EXIT_COMMANDS:
        return None
    if command == "ADD":
        return mutations.cmd_add(store_state, tokens)
    if command == "PREF":
        return mutations.cmd_pref(store_state, tokens)
    if command == "UPDATE":
        return mutations.cmd_update(store_state, tokens)
    if command == "DEL":
        return mutations.cmd_del(store_state, tokens)
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return history.cmd_undo(store_state)
    if command == "REC":
        return ranking.cmd_rec(store_state, tokens)
    if command == "SEARCH":
        return query.cmd_search(store_state, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return analytics.cmd_stats(store_state)
    return ["ERR BAD_CMD"]


def run(stream):
    """Drain the input stream, buffering one line per response."""
    state = store.new_store()
    output = []
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        result = dispatch(state, tokens)
        if result is None:
            break
        output.extend(result)
    if output:
        print("\n".join(output))


def main():
    """Process entry point."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
