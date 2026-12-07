"""stdin-to-stdout command router for the layout editor."""

import sys

from domain import KINDS
from journal import JournalLog
from lexer import LexError, check_keys, decode_line
from metrics import MetricsCalculator, render_filter
from ops import OperationEngine
from registry import Registry
from search import apply_filter, decode_filter


def dispatch(command, fields, engine, journal, registry):
    """Route one decoded command, returning output lines or None to stop."""
    if command in ("EXIT", "QUIT"):
        return []
    if command == "REGISTER":
        return [engine.register(fields)]
    if command == "UPDATE":
        return [engine.update(fields)]
    if command == "REMOVE":
        return [engine.remove(fields)]
    if command == "ALIGN":
        return [engine.align(fields)]
    if command == "ROLLBACK":
        return [engine.rollback(fields)]
    if command == "FILTER":
        plan = decode_filter(fields)
        return render_filter(apply_filter(registry.all(), plan))
    if command == "REPORT":
        calculator = MetricsCalculator(registry)
        if "id" in fields:
            check_keys(fields, ("id",))
            from lexer import parse_id

            eid = parse_id(fields["id"])
            item = registry.get(eid)
            if item is None:
                raise LexError("NOT_FOUND")
            return [calculator.item_report(item)]
        check_keys(fields, ("scope",))
        if fields["scope"] != "all":
            raise LexError("ARG")
        return [calculator.summary_report()]
    raise LexError("SYNTAX")


def run_cli(stream):
    """Consume the line protocol until EOF or an explicit exit token."""
    registry = Registry()
    journal = JournalLog(registry.state())
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, fields = decode_line(line)
            lines = dispatch(command, fields, engine, journal, registry)
            for line_out in lines:
                print(line_out)
            if command in ("EXIT", "QUIT"):
                return 0
        except LexError as error:
            print(f"ERR {error.code}")
        except (KeyError, ValueError, TypeError):
            print("ERR SYNTAX")
    return 0


def main():
    """Program entry point."""
    return run_cli(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
