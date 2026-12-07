"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(st, toks):
    """Route one tokenized line to its command handler."""
    cmd = toks[0]
    if cmd == "INIT":
        return mutations.run_init(st, toks)
    if cmd == "ROLL":
        return mutations.run_roll(st, toks)
    if cmd == "DROP":
        return mutations.run_drop(st, toks)
    if cmd == "UNDO":
        return history.run_undo(st, toks)
    if cmd == "RANK":
        return ranking.run_rank(st, toks)
    if cmd == "QUERY":
        return query.run_query(st, toks)
    if cmd == "STATS":
        return analytics.run_stats(st, toks)
    return parser.fail("E_SYNTAX")


def main():
    st = store.new_state()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        toks = parser.tokenize(line)
        if toks[0] == "QUIT":
            break
        out = dispatch(st, toks)
        if out:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
