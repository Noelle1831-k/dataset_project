"""Command dispatcher and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser as P
import query
import ranking
import store


def handle_line(state, toks):
    cmd = P.command_of(toks)
    lines = mutations.apply(state, cmd, toks)
    if lines is not None:
        return lines
    if cmd == "UNDO":
        return history.handle(state, toks)
    if cmd == "LIST":
        return query.handle(state, toks)
    if cmd == "TOP":
        return ranking.handle(state, toks)
    if cmd == "STATS":
        return analytics.stats(state, toks)
    if cmd == "EXPORT":
        return analytics.handle(state, toks)
    return ["ERR E_CMD"]


def run(lines):
    state = store.new_state()
    out = []
    for raw in lines:
        toks = P.tokenize(raw)
        if not toks:
            continue
        if P.command_of(toks) == "QUIT":
            break
        out.extend(handle_line(state, toks))
    return out


def main():
    data = sys.stdin.read()
    for line in run(data.splitlines()):
        print(line)


if __name__ == "__main__":
    main()
