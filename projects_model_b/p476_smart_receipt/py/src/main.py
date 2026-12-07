"""Table-driven stdin/stdout command router for Smart Receipt."""
import sys

from domain import receipt_line
from journal import JournalLog
from lexer import InputError, check_fields, tokenize
from metrics import report_lines
from ops import OperationEngine
from registry import Registry
from search import filter_receipts


def route(command, fields, engine, registry):
    """Execute one parsed command and return output lines."""
    if command == "REGISTER":
        return [engine.register(fields)]
    if command == "UPDATE":
        return [engine.update(fields)]
    if command == "REMOVE":
        return [engine.remove(fields)]
    if command == "ROLLBACK":
        return [engine.rollback(fields)]
    if command == "INSPECT":
        return [receipt_line(engine.inspect(fields))]
    if command == "FILTER":
        rows = filter_receipts(registry.values(), fields)
        return [receipt_line(row) for row in rows] if rows else ["EMPTY"]
    if command == "REPORT":
        check_fields(fields, (), ())
        return report_lines(registry.values())
    raise InputError("UNKNOWN")


def main():
    """Consume commands until EOF or an explicit exit token."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    output = []
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = line.split(None, 1)
        command = parts[0].upper()
        tail = parts[1] if len(parts) > 1 else ""
        try:
            fields = tokenize(tail)
            if command in ("EXIT", "QUIT", "EOF"):
                if fields:
                    raise InputError("BAD_ARG")
                break
            output.extend(route(command, fields, engine, registry))
        except InputError as error:
            output.append("ERR {}".format(error.code))
        except Exception:
            output.append("ERR INTERNAL")
    if output:
        print("\n".join(output))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
