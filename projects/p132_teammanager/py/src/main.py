"""stdin -> stdout command router for the TeamManager engine."""

import sys

import analytics
import mutations
import parser
import query
import store


def dispatch(state, line):
    """Return output lines for one command, or None to end the session."""
    tokens = parser.tokenize(line)
    if not tokens:
        return []
    head = tokens[0].upper()
    if head == "QUIT":
        return None
    if head == "INIT":
        return mutations.cmd_init(state, tokens)
    if head == "SIGN":
        return mutations.cmd_sign(state, tokens)
    if head == "TRAIN":
        return mutations.cmd_train(state, tokens)
    if head == "RELEASE":
        return mutations.cmd_release(state, tokens)
    if head == "MATCH":
        return mutations.cmd_match(state, tokens)
    if head == "UNDO":
        return mutations.cmd_undo(state, tokens)
    if head == "QUERY":
        return query.cmd_query(state, tokens)
    if head == "STATS":
        return analytics.cmd_stats(state, tokens)
    if head == "STATE":
        return query.cmd_state(state, tokens)
    return ["ERR CMD"]


def main():
    state = store.new_state(0, 0)
    for line in sys.stdin:
        result = dispatch(state, line)
        if result is None:
            break
        for out in result:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
