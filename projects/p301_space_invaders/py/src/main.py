"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def do_init(w, hist, tokens):
    """INIT <width> <height> resets the whole run."""
    if len(tokens) != 3:
        return ["ERR ARGS"]
    width, okw = parser.parse_int_arg(tokens, 1, 1, 99)
    height, okh = parser.parse_int_arg(tokens, 2, 1, 99)
    if not (okw and okh):
        return ["ERR RANGE"]
    w.reset(width, height)
    hist.clear()
    return ["OK INIT %d %d" % (width, height)]


def mutate(w, hist, fn, tokens):
    """Run one state-changing handler with rollback-on-error semantics."""
    hist.push(w)
    line = fn(w, tokens)
    if line.startswith("ERR"):
        hist.stack.pop()
        return [line]
    return [line]


def do_undo(w, hist, tokens):
    """UNDO <n> restores earlier snapshots."""
    if len(tokens) != 2:
        return ["ERR ARGS"]
    n, ok = parser.parse_int_arg(tokens, 1, 1, 50)
    if not ok:
        return ["ERR RANGE"]
    return [history.undo(w, hist, n)]


def dispatch(w, hist, tokens):
    """Map the leading verb to a handler; None signals QUIT."""
    cmd = tokens[0]
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return do_init(w, hist, tokens)
    if not w.inited:
        return ["ERR NOINIT"]
    if cmd == "ADD":
        return mutate(w, hist, mutations.add_entity, tokens)
    if cmd == "MOVE":
        return mutate(w, hist, mutations.move_entity, tokens)
    if cmd == "SHOOT":
        return mutate(w, hist, mutations.shoot, tokens)
    if cmd == "STEP":
        return mutate(w, hist, mutations.step, tokens)
    if cmd == "UNDO":
        return do_undo(w, hist, tokens)
    if cmd == "QUERY":
        return query.dispatch_query(w, tokens)
    if cmd == "RANK":
        return ranking.rank(w, tokens)
    if cmd == "STATS":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return analytics.stats(w, hist)
    if cmd == "STATE":
        if len(tokens) != 1:
            return ["ERR ARGS"]
        return analytics.state(w, hist)
    return ["ERR SYNTAX"]


def main():
    """Read lines until EOF or QUIT, echoing one response per command."""
    world = store.World()
    hist = history.History()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        out = dispatch(world, hist, tokens)
        if out is None:
            break
        for line in out:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
