"""Command router and stdin/stdout execution loop."""

import sys

from analytics import cmd_stats
from history import History
from mutations import cmd_deploy, cmd_init, cmd_retire, cmd_step, cmd_upgrade
from parser import parse_int, tokenize
from query import cmd_query
from ranking import top_lines
from store import new_state

MUTATING = ("DEPLOY", "UPGRADE", "RETIRE", "STEP")


def dispatch(state, history, parts):
    """Execute one tokenized command, returning output lines."""
    cmd = parts[0]
    args = parts[1:]
    if cmd == "INIT":
        history.clear()
        return cmd_init(state, args)
    if cmd == "DEPLOY":
        return with_undo(state, history, cmd_deploy, args)
    if cmd == "UPGRADE":
        return with_undo(state, history, cmd_upgrade, args)
    if cmd == "RETIRE":
        return with_undo(state, history, cmd_retire, args)
    if cmd == "STEP":
        return with_undo(state, history, cmd_step, args)
    if cmd == "QUERY":
        return cmd_query(state, args)
    if cmd == "STATS":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        return cmd_stats(state)
    if cmd == "UNDO":
        if len(args) != 0:
            return ["ERR SYNTAX"]
        if not state.inited:
            return ["ERR NO_INIT"]
        frame = history.rollback(state)
        if frame is None:
            return ["ERR NO_HISTORY"]
        return ["ROLLBACK DEPTH=%d TICK=%d" % (history.depth(), state.tick)]
    if cmd == "TOP":
        if not state.inited:
            return ["ERR NO_INIT"]
        if len(args) != 1:
            return ["ERR SYNTAX"]
        return top_command(state, args[0])
    return ["ERR UNKNOWN_CMD"]


def with_undo(state, history, handler, args):
    """Run a mutating handler under a snapshot; drop it when it errors."""
    pushed = history.push(state)
    lines = handler(state, args)
    if len(lines) > 0 and lines[0].startswith("ERR "):
        if pushed:
            history.pop()
        return lines
    return lines


def top_command(state, raw):
    k = parse_int(raw)
    if k is None:
        return ["ERR ARG"]
    if k < 1 or k > len(state.units):
        return ["ERR ARG"]
    return top_lines(state, k)


def run():
    """Read stdin lines until EOF or QUIT and echo every command result."""
    state = new_state()
    history = History()
    for raw in sys.stdin:
        line = raw.rstrip("\r\n")
        parts = tokenize(line)
        if len(parts) == 0:
            continue
        cmd = parts[0]
        if cmd == "QUIT":
            if len(parts) != 1:
                print("ERR SYNTAX")
                continue
            if state.inited:
                print("BYE TICK=%d" % state.tick)
            else:
                print("BYE")
            return 0
        lines = dispatch(state, history, parts)
        for out in lines:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(run())
