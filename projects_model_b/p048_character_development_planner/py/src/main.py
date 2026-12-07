"""Command router and stdin -> stdout line-protocol loop."""

import sys

from lexer import Fault, decode_fields, split_argv
from metrics import render_filter, render_report
from metrics import render_leaderboard
from ops import OperationEngine
from search import apply_filter, rank_top

STOP_WORDS = ("EXIT", "QUIT")


def dispatch(engine, head, tokens):
    """Route one command head onto the operation or query surface."""
    fields = decode_fields(tokens)
    if head == "REGISTER":
        return engine.register(fields)
    if head == "INVEST":
        return engine.invest(fields)
    if head == "PLAN":
        return engine.plan(fields)
    if head == "ROLLBACK":
        return engine.rollback(fields)
    if head == "FILTER":
        return render_filter(apply_filter(engine.registry, fields))
    if head == "LEADERBOARD":
        return render_leaderboard(rank_top(engine.registry, fields))
    if head == "REPORT":
        return render_report(engine.registry, fields)
    raise Fault("UNKNOWN_CMD")


def run(stream):
    """Consume the script until EXIT/QUIT or EOF; always return 0."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            head, tokens = split_argv(line)
        except Fault as fault:
            print("ERR " + fault.code)
            continue
        if head in STOP_WORDS:
            break
        try:
            for out_line in dispatch(engine, head, tokens):
                print(out_line)
        except Fault as fault:
            print("ERR " + fault.code)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
