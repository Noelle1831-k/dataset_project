"""Command table, argument validation table and the stdin->stdout loop."""

import sys

import metrics
import search
from domain import mode_code
from journal import JournalLog
from lexer import LexError, decode_id, decode_int, parse_args, tokenize
from ops import OperationEngine
from registry import Registry

MODES = ("NOTE", "INTERVAL")
MAX_SEED = 9999


class Context:
    """Holds the two stores and the operation engine for one session."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)


def cmd_register(ctx, args):
    mode = mode_code(args["mode"]) if args["mode"] in MODES else _bad_mode()
    return ctx.engine.register(decode_id(args["id"]), mode,
                               decode_int(args["level"], 1, 5),
                               decode_int(args["seed"], 0, MAX_SEED))


def _bad_mode():
    raise ValueError("mode")


def cmd_answer(ctx, args):
    return ctx.engine.answer(decode_id(args["id"]),
                             decode_int(args["value"], 1, 12),
                             decode_int(args["latency"], 0, 60000))


def cmd_inspect(ctx, args):
    exercise = ctx.registry.get(decode_id(args["id"]))
    if exercise is None:
        raise LexError("NOT_FOUND")
    return [metrics.inspect_line(exercise)]


def cmd_filter(ctx, args):
    mode = args["mode"]
    if mode not in ("ALL", "NOTE", "INTERVAL"):
        raise ValueError("mode")
    low = decode_int(args["min_level"], 1, 5)
    high = decode_int(args["max_level"], 1, 5)
    hits = search.filter_exercises(ctx.registry, mode, low, high)
    lines = ["OK FILTER count=%d mode=%s min_level=%d max_level=%d"
             % (len(hits), mode, low, high)]
    for exercise in hits:
        lines.append(metrics.item_line(exercise))
    return lines


def cmd_leaderboard(ctx, args):
    by = args["by"]
    if by not in search.METRIC_NAMES:
        raise ValueError("by")
    rows = search.leaderboard(ctx.registry, decode_int(args["k"], 1, 10), by)
    lines = ["OK LEADERBOARD by=%s count=%d" % (by, len(rows))]
    for index, row in enumerate(rows):
        lines.append(metrics.rank_line(index + 1, row))
    return lines


def cmd_rollback(ctx, args):
    return ctx.engine.rollback(decode_int(args["n"], 1, 50))


def cmd_report(ctx, args):
    return [metrics.report_line(ctx.registry)]


COMMANDS = {
    "REGISTER": (("id", "mode", "level", "seed"), (), cmd_register),
    "ANSWER": (("id", "value", "latency"), (), cmd_answer),
    "INSPECT": (("id",), (), cmd_inspect),
    "FILTER": (("mode", "min_level", "max_level"), (), cmd_filter),
    "LEADERBOARD": (("k", "by"), (), cmd_leaderboard),
    "ROLLBACK": (("n",), (), cmd_rollback),
    "REPORT": ((), (), cmd_report),
}
STOP_WORDS = ("EXIT", "QUIT")


def handle_line(ctx, line):
    """Dispatch one non-blank line; returns (output lines, stop flag)."""
    tokens = tokenize(line)
    name = tokens[0]
    if name in STOP_WORDS:
        if len(tokens) != 1:
            raise LexError("SYNTAX")
        return ["OK EXIT"], True
    entry = COMMANDS.get(name)
    if entry is None:
        raise LexError("UNKNOWN_CMD")
    required, optional, handler = entry
    args = parse_args(tokens[1:], required, optional)
    return handler(ctx, args), False


def run(stream=None):
    """Read commands until EOF or EXIT, always exiting 0."""
    source = stream if stream is not None else sys.stdin
    ctx = Context()
    stop = False
    while not stop:
        raw = source.readline()
        if not raw:
            break
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = handle_line(ctx, line)
        except LexError as err:
            print("ERR %s" % err.code)
            continue
        except ValueError:
            print("ERR ARG")
            continue
        for output in lines:
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(run())
