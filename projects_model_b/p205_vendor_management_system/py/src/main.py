"""Command router and stdin -> stdout protocol loop."""

import sys

import metrics
import ops
import search
from journal import JournalLog
from lexer import tokenize
from registry import Repository

STOP_WORDS = ("EXIT", "QUIT")


def build_table():
    """Map protocol verbs onto engine entry points."""
    return {
        "REGISTER": ops.op_register,
        "UPDATE": ops.op_update,
        "REMOVE": ops.op_remove,
        "RATE": ops.op_rate,
        "ROLLBACK": ops.op_rollback,
        "FILTER": search.handle_filter,
        "REPORT": metrics.handle_report,
    }


def dispatch(table, reg, jrn, tok):
    """Route one decoded line, degrading to an error line on failure."""
    handler = table.get(tok["cmd"])
    if handler is None:
        return ["ERR SYNTAX unknown command " + tok["cmd"]]
    if tok["err"] != "":
        return ["ERR " + tok["err"] + " duplicate field"]
    try:
        return handler(reg, jrn, tok)
    except Exception:
        return ["ERR INTERNAL engine failure"]


def run_stream(stream):
    """Drain the protocol stream until EOF or an explicit stop word."""
    reg = Repository()
    jrn = JournalLog()
    table = build_table()
    while True:
        line = stream.readline()
        if line == "":
            break
        text = line.strip()
        if len(text) == 0:
            continue
        tok = tokenize(text)
        if tok["cmd"] in STOP_WORDS:
            break
        for out in dispatch(table, reg, jrn, tok):
            print(out)
    return 0


def main():
    """Process entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
