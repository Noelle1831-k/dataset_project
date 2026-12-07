"""stdin -> stdout command router and execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(state, hist, tokens):
    """Execute one non-empty token list; None means the session ended."""
    cmd = tokens[0]
    args = tokens[1:]
    if cmd == "QUIT":
        return None
    if cmd == "CANVAS":
        return mutations.cmd_canvas(state, hist, args)
    if cmd == "IMAGE":
        return mutations.cmd_image(state, hist, args)
    if cmd == "FRAME":
        return mutations.cmd_frame(state, hist, args)
    if cmd == "PLACE":
        return mutations.cmd_place(state, hist, args)
    if cmd == "GEOM":
        return mutations.cmd_geom(state, hist, args)
    if cmd == "DROP":
        return mutations.cmd_drop(state, hist, args)
    if cmd == "UNDO":
        return mutations.cmd_undo(state, hist, args)
    if cmd == "LIST":
        return query.cmd_list(state, args)
    if cmd == "RANK":
        return ranking.cmd_rank(state, args)
    if cmd == "STATS":
        return analytics.cmd_stats(state, args)
    return "ERR E_CMD"


def main():
    state = store.State()
    hist = history.History()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        output = dispatch(state, hist, tokens)
        if output is None:
            break
        print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
