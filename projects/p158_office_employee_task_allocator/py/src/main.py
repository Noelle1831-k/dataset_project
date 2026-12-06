"""Stdin/stdout protocol loop and command router."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
try:
    from . import parser, store, mutations, query, history
except ImportError:
    import parser
    import store
    import mutations
    import query
    import history


def dispatch(st, hist, toks):
    cmd = toks[0]
    rest = toks[1:]
    if cmd == "EMP":
        return [mutations.add_emp(st, rest, hist)]
    if cmd == "TASK":
        return [mutations.add_task(st, rest, hist)]
    if cmd == "ASSIGN":
        return [mutations.assign(st, rest, hist)]
    if cmd == "MOVE":
        return [mutations.move(st, rest, hist)]
    if cmd == "PROG":
        return [mutations.progress(st, rest, hist)]
    if cmd == "REPORT":
        return query.report(st, rest)
    if cmd == "UNDO":
        return [history.undo(st, hist)]
    return ["ERR UNKNOWN"]


def run(stream, out):
    st = store.new_store()
    hist = history.new_history()
    for raw in stream:
        toks = parser.tokenize(raw)
        if len(toks) == 0:
            continue
        if toks[0] == "QUIT":
            break
        for line in dispatch(st, hist, toks):
            out.write(line)
            out.write("\n")
    return 0


def main():
    code = run(sys.stdin, sys.stdout)
    return code


if __name__ == "__main__":
    sys.exit(main())
