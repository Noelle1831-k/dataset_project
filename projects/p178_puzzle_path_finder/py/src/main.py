"""CLI router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
from store import State


def undo_line(state):
    """Execute undo and format the inverse action that was replayed."""
    kind = history.undo(state)
    if kind is None:
        return "ERR NO_HISTORY"
    state.undos += 1
    label = "PLACE" if kind == "P" else ("ROTATE" if kind == "R" else "STEP")
    return "OK UNDO %s moves=%d arrows=%d pos=%d,%d" % (
        label, state.moves, state.arrow_count, state.pos[0] + 1, state.pos[1] + 1)


def dispatch(state, command, args):
    """Route one parsed command and return output text plus quit flag."""
    if command == "QUIT":
        if len(args) != 0:
            return "ERR BAD_ARGS", False
        return None, True
    state.commands += 1
    if command == "INIT":
        return mutations.do_init(state, args), False
    if not state.active:
        return "ERR NO_INIT", False
    if command == "PLACE":
        return mutations.do_place(state, args), False
    if command == "ROTATE":
        return mutations.do_rotate(state, args), False
    if command == "STEP":
        return mutations.do_step(state, args), False
    if command == "UNDO":
        if len(args) != 0:
            return "ERR BAD_ARGS", False
        return undo_line(state), False
    if command == "EVAL":
        if len(args) != 0:
            return "ERR BAD_ARGS", False
        return analytics.eval_line(state), False
    if command == "STATS":
        if len(args) != 0:
            return "ERR BAD_ARGS", False
        return analytics.stats_line(state), False
    return "ERR UNKNOWN", False


def main():
    """Process protocol lines until QUIT or EOF."""
    state = State()
    for raw_line in sys.stdin:
        tokens = parser.split_tokens(raw_line)
        if len(tokens) == 0:
            continue
        output, stop = dispatch(state, tokens[0], tokens[1:])
        if stop:
            break
        if output.startswith("ERR"):
            state.errors += 1
        else:
            state.valid += 1
        print(output)


if __name__ == "__main__":
    main()
