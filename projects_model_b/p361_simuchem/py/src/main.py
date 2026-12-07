"""Table-driven command router and stdin/stdout protocol loop."""

import sys

from domain import FIELD_LIMITS, MAX_CYCLES
from journal import JournalLog
from lexer import LexError, choose_mode, parse_int, require_keys, tokenize
from metrics import range_lines, stats_lines, summary_lines, top_lines
from ops import OperationEngine
from registry import Registry


def report(fields, registry):
    """Dispatch the four deterministic REPORT modes."""
    require_keys(fields, {"mode", "k", "min", "max"})
    mode = choose_mode(fields, ("summary", "top", "range", "stats"))
    if mode == "summary":
        require_keys(fields, {"mode"})
        return summary_lines(registry.all(), registry.total_runs())
    if mode == "stats":
        require_keys(fields, {"mode"})
        return stats_lines(registry.all())
    if mode == "top":
        require_keys(fields, {"mode", "k"})
        return top_lines(registry.all(), parse_int(fields, "k", 1, 100, default=5))
    require_keys(fields, {"mode", "min", "max"})
    low = parse_int(fields, "min", 0, 10000, default=0)
    high = parse_int(fields, "max", 0, 10000, default=10000)
    if low > high:
        raise LexError("RANGE")
    return range_lines(registry.all(), low, high)


def dispatch(command, fields, engine):
    """Execute one non-report command or raise a protocol error."""
    if command == "DEFINE":
        return engine.define(fields)
    if command == "RUN":
        return engine.run(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    raise LexError("COMMAND")


def main():
    """Read commands until EOF/EXIT and keep every failure non-fatal."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if not line or not line.strip():
            if not line:
                break
            continue
        try:
            command, fields = tokenize(line)
            if command in ("EXIT", "QUIT"):
                require_keys(fields, set())
                break
            if command == "REPORT":
                lines = report(fields, registry)
            else:
                lines = dispatch(command, fields, engine)
            for text in lines:
                print(text)
        except LexError as exc:
            print("ERR %s" % exc.code)
        except Exception:
            print("ERR INTERNAL")


if __name__ == "__main__":
    main()
