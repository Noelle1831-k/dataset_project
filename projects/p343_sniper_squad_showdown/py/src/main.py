"""Command dispatcher and stdin -> stdout execution loop."""

import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)

import parser
import store
import mutations
import history
import query


def run_line(state, stack, line):
    """Execute one input line; returns (output lines, keep running)."""
    toks = parser.tokenize(line)
    if len(toks) == 0:
        return ([], True)
    cmd = toks[0].upper()
    if cmd == "QUIT":
        return ([], False)
    if cmd == "INIT":
        return (mutations.cmd_init(state, toks), True)
    if cmd == "UNDO":
        return (history.cmd_undo(state, toks, stack), True)
    snapshotted = False
    if history.is_mutating(cmd):
        history.push(state, stack)
        snapshotted = True
    out = None
    if cmd == "RECRUIT":
        out = mutations.cmd_recruit(state, toks)
    elif cmd == "TARGET":
        out = mutations.cmd_target(state, toks)
    elif cmd == "PLAN":
        out = mutations.cmd_plan(state, toks)
    elif cmd == "STEP":
        out = mutations.cmd_step(state, toks)
    elif cmd == "QUERY":
        out = query.dispatch(state, toks)
    if out is None:
        if snapshotted:
            stack.pop()
        return (["ERR UNKNOWN"], True)
    if snapshotted and len(stack) > 0 and out[0].startswith("ERR "):
        stack.pop()
    return (out, True)


def main():
    """Read every line from stdin and print the protocol responses."""
    state = store.new_state()
    stack = []
    data = sys.stdin.read()
    for raw in data.split("\n"):
        out, alive = run_line(state, stack, raw)
        for line in out:
            print(line)
        if not alive:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
