"""Command router and stdin to stdout execution loop."""

import sys

import parser as P
import store as S
import mutations as M
import history as H
import query as Q
import analytics as A


def dispatch(state, tokens):
    """Execute one tokenized command; returns (alive, output lines)."""
    cmd = tokens[0].upper()
    args = tokens[1:]
    entry = None
    if cmd == "QUIT":
        if args:
            return True, ["ERR ARG"]
        return False, []
    if cmd == "ADD":
        code, payload, entry = M.add_monster(state, args)
    elif cmd == "UPDATE":
        code, payload, entry = M.update_monster(state, args)
    elif cmd == "DEFEAT":
        code, payload, entry = M.defeat_monster(state, args)
    elif cmd == "QUERY":
        code, payload = Q.detail(state, args)
    elif cmd == "SEARCH":
        code, payload = Q.search(state, args)
    elif cmd == "STATS":
        code, payload = A.stats(state, args)
    elif cmd == "UNDO":
        if args:
            code, payload = "ERR", "ARG"
        else:
            code, payload = H.undo(state)
    else:
        return True, ["ERR CMD"]
    if code != "OK":
        return True, ["ERR " + payload]
    H.record(state, entry)
    return True, payload.split("\n")


def run(stream):
    """Read commands until EOF or QUIT; blank lines are skipped."""
    state = S.new_state()
    H.init_state(state)
    for raw in stream:
        line = raw.rstrip("\r\n")
        tokens = P.tokenize(line)
        if not tokens:
            continue
        alive, lines = dispatch(state, tokens)
        for out in lines:
            print(out)
        if not alive:
            break
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
