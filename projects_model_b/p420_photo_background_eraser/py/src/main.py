"""Command router and stdin/stdout line-protocol event loop."""

import sys

import ops
from lexer import (
    LexError,
    decode_color,
    decode_id,
    decode_int,
    parse_line,
    require_args,
)
from metrics import (
    create_line,
    erase_line,
    inspect_line,
    leaderboard_header,
    leaderboard_row,
    replace_line,
    restore_line,
    rollback_line,
)
from registry import Registry
from search import leaderboard


def _create(args, registry):
    image_id, width, height, bg = require_args(args, ("id", "w", "h", "bg"))
    image = ops.create(
        registry,
        decode_id(image_id),
        decode_int(width, 1),
        decode_int(height, 1),
        decode_color(bg),
    )
    return [create_line(image)]


def _rectangle(args, registry, erase):
    image_id, x, y, w, h = require_args(args, ("id", "x", "y", "w", "h"))
    values = (decode_id(image_id), decode_int(x), decode_int(y), decode_int(w), decode_int(h))
    if erase:
        image, changed = ops.erase(registry, *values)
        return [erase_line(image, changed)]
    image, changed = ops.restore(registry, *values)
    return [restore_line(image, changed)]


def _replace(args, registry):
    image_id, bg = require_args(args, ("id", "bg"))
    return [replace_line(ops.replace(registry, decode_id(image_id), decode_color(bg)))]


def _rollback(args, registry):
    image_id, steps = require_args(args, ("id", "steps"))
    image, revisions = ops.rollback(registry, decode_id(image_id), decode_int(steps, 1))
    return [rollback_line(image, decode_int(steps, 1), revisions[0])]


def _inspect(args, registry):
    image = ops._lookup(registry, decode_id(require_args(args, ("id",))[0]))
    return [inspect_line(image)]


def _leaderboard(args, registry):
    allowed = {"metric", "top", "state"}
    if any(key not in allowed for key in args):
        raise LexError("BAD_ARG")
    metric = args.get("metric", "coverage").lower()
    state = args.get("state", "all").lower()
    top = decode_int(args.get("top", "5"), 1, 100)
    if metric not in ("coverage", "erased", "id") or state not in (
        "all", "untouched", "editing", "ready"
    ):
        raise LexError("BAD_ARG")
    matched, rows = leaderboard(registry, state, metric, top)
    lines = [leaderboard_header(matched, len(rows))]
    for rank, image in enumerate(rows, 1):
        lines.append(leaderboard_row(rank, image))
    return lines


def dispatch(command, args, registry):
    """Route one parsed command and return output lines plus a stop flag."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise LexError("BAD_ARG")
        return [], True
    table = {
        "CREATE": _create,
        "ERASE": lambda a, r: _rectangle(a, r, True),
        "RESTORE": lambda a, r: _rectangle(a, r, False),
        "REPLACE": _replace,
        "ROLLBACK": _rollback,
        "INSPECT": _inspect,
        "LEADERBOARD": _leaderboard,
    }
    handler = table.get(command)
    if handler is None:
        raise LexError("UNKNOWN_COMMAND")
    return handler(args, registry), False


def run(stream):
    """Consume non-blank protocol lines until EOF, EXIT, or QUIT."""
    registry = Registry()
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        try:
            command, args = parse_line(line)
            lines, stop = dispatch(command, args, registry)
            for output in lines:
                print(output)
            if stop:
                break
        except LexError as err:
            print("ERR %s" % err.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


def main():
    """Process entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
