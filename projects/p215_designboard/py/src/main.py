"""stdin -> stdout dispatcher for the DesignBoard engine."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def dispatch(canvas, stack, cmd, args):
    """Execute one parsed command and return the emitted output lines."""
    if cmd == "CANVAS":
        return [mutations.cmd_canvas(canvas, args)]
    if cmd == "ADD":
        return [mutations.cmd_add(canvas, args)]
    if cmd == "MOVE":
        return [mutations.cmd_move(canvas, args)]
    if cmd == "STYLE":
        return [mutations.cmd_style(canvas, args)]
    if cmd == "LINK":
        return [mutations.cmd_link(canvas, args)]
    if cmd == "DEL":
        return [mutations.cmd_del(canvas, args)]
    if cmd == "UNDO":
        return [history.cmd_undo(canvas, args, stack)]
    if cmd == "QUERY":
        return query.dispatch(canvas, args)
    if cmd == "RANK":
        return ranking.cmd_rank(canvas, args)
    if cmd == "STATS":
        return stats_block(canvas, args)
    if cmd == "EXPORT":
        return export_block(canvas, args)
    return ["ERR BAD_CMD"]


def stats_block(canvas, args):
    """STATS requires no arguments and an initialized canvas."""
    if len(args) != 0:
        return ["ERR BAD_ARG"]
    if not canvas.ready():
        return ["ERR NO_CANVAS"]
    return analytics.stats_lines(canvas)


def export_block(canvas, args):
    """EXPORT requires no arguments and an initialized canvas."""
    if len(args) != 0:
        return ["ERR BAD_ARG"]
    return analytics.export_lines(canvas)


def run_line(canvas, stack, line):
    """Parse and execute a single input line, returning output lines."""
    tokens = parser.tokenize(line)
    if len(tokens) == 0:
        return []
    cmd = tokens[0].upper()
    if cmd == "QUIT":
        return None
    argv = tokens[1:]
    if not history.should_record(cmd):
        return dispatch(canvas, stack, cmd, argv)
    frame = history.snapshot(canvas, cmd)
    result = dispatch(canvas, stack, cmd, argv)
    if result[0].startswith("OK"):
        history.push(stack, frame)
    return result


def main():
    """Read the whole stream, execute line by line, write to stdout."""
    canvas = store.Canvas()
    stack = []
    text = sys.stdin.read()
    for raw in text.split("\n"):
        out = run_line(canvas, stack, raw)
        if out is None:
            break
        index = 0
        while index < len(out):
            print(out[index])
            index += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
