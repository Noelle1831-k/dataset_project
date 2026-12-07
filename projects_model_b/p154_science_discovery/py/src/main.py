"""Table-driven stdin/stdout command router."""
import sys

from domain import valid_field
from journal import JournalLog
from lexer import COMMANDS, parse_int, tokenize, valid_id
from metrics import calculate, render_report
from ops import OperationEngine
from registry import Registry
from search import build_query, filter_experiments, render_filter


def process_line(line, registry, engine):
    """Execute one line and return (error_code, list_of_output_lines)."""
    tokens = tokenize(line)
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return None, None
    if command not in COMMANDS:
        return "CMD", []
    if command == "REGISTER":
        if len(tokens) != 4:
            return "ARGS", []
        if not valid_id(tokens[1]):
            return "SYNTAX", []
        if not valid_field(tokens[2]):
            return "FIELD", []
        tier = parse_int(tokens[3], 1, 5)
        if tier is None:
            return "TIER", []
        code, message = engine.register(tokens[1], tokens[2], tier)
        return code, [message] if message else []
    if command == "RUN":
        if len(tokens) != 3:
            return "ARGS", []
        if not valid_id(tokens[1]):
            return "SYNTAX", []
        samples = parse_int(tokens[2], 1, 200)
        if samples is None:
            return "RANGE", []
        code, message = engine.run(tokens[1], samples)
        return code, [message] if message else []
    if command == "UPDATE":
        if len(tokens) != 3:
            return "ARGS", []
        if not valid_id(tokens[1]):
            return "SYNTAX", []
        tier = parse_int(tokens[2], 1, 5)
        if tier is None:
            return "TIER", []
        code, message = engine.update(tokens[1], tier)
        return code, [message] if message else []
    if command == "REMOVE":
        if len(tokens) != 2:
            return "ARGS", []
        if not valid_id(tokens[1]):
            return "SYNTAX", []
        code, message = engine.remove(tokens[1])
        return code, [message] if message else []
    if command == "ROLLBACK":
        if len(tokens) != 2:
            return "ARGS", []
        if not valid_id(tokens[1]):
            return "SYNTAX", []
        code, message = engine.rollback(tokens[1])
        return code, [message] if message else []
    if command == "FILTER":
        allowed = ("field", "status", "min", "sort", "limit")
        from lexer import parse_pairs
        ok, pairs = parse_pairs(tokens[1:], allowed)
        if not ok:
            return "ARGS", []
        code, query = build_query(pairs)
        if code is not None:
            return code, []
        total, rows = filter_experiments(registry, query)
        return None, render_filter(total, rows)
    if len(tokens) != 1:
        return "ARGS", []
    return None, render_report(calculate(registry))


def main():
    """Run the protocol until EXIT, QUIT, or EOF."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in sys.stdin:
        if not raw_line.strip():
            continue
        code, lines = process_line(raw_line, registry, engine)
        if lines is None:
            return 0
        if code is not None:
            print("ERR %s" % code)
            continue
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
