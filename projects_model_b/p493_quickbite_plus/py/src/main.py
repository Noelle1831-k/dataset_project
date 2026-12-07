"""stdin/stdout CLI entry point and command routing table."""

import sys

import journal
import lexer
import metrics
import ops
import registry


def make_engine():
    reg = registry.Registry()
    log = journal.Journal()
    table = {
        "REGISTER": lambda pairs: ops.op_register(reg, log, pairs),
        "UPDATE": lambda pairs: ops.op_update(reg, log, pairs),
        "REMOVE": lambda pairs: ops.op_remove(reg, log, pairs),
        "FILTER": lambda pairs: ops.op_filter(reg, log, pairs),
        "PLAN": lambda pairs: ops.op_plan(reg, log, pairs),
        "ROLLBACK": lambda pairs: ops.op_rollback(reg, log, pairs),
        "REPORT": lambda pairs: ops.op_report(reg, log, pairs, metrics),
    }
    return reg, table


def emit_error(code):
    sys.stdout.write("ERR %s\n" % code)


def run():
    reg, table = make_engine()
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            break
        if not raw.strip():
            continue
        parsed = lexer.parse_line(raw)
        if parsed is None:
            emit_error("SYNTAX")
            continue
        command, pairs = parsed
        if command in ("EXIT", "QUIT"):
            if pairs:
                emit_error("BAD_ARG")
                continue
            break
        reg.commands += 1
        handler = table.get(command)
        if handler is None:
            emit_error("UNKNOWN_CMD")
            continue
        try:
            status, lines = handler(pairs)
        except (ValueError, TypeError, KeyError):
            status, lines = "INTERNAL", []
        if status != "OK":
            emit_error(status)
            continue
        for line in lines:
            sys.stdout.write(line + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
