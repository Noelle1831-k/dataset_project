"""Stdin/stdout command router for the secure password vault."""

import sys

from domain import GRADES
from journal import Journal
from lexer import LexError, parse_int, tokenize, valid_vault
from ops import OperationEngine, ensure_keys
from registry import Registry
from search import render_filter
from metrics import render_report

SORTS = {"id", "strength", "service"}


def handle_filter(args, registry):
    ensure_keys(args, (), ("vault", "min_strength", "grade", "sort", "limit"))
    vault = args.get("vault")
    if vault is not None and not valid_vault(vault):
        raise LexError("ARG")
    min_strength = parse_int(args.get("min_strength", "0"), 0, 10000)
    grade = args.get("grade")
    if grade is not None and grade not in GRADES:
        raise LexError("ARG")
    order = args.get("sort", "id")
    if order not in SORTS:
        raise LexError("ARG")
    limit = parse_int(args.get("limit", "100"), 1, 100)
    result = render_filter(registry.all_entries(), vault, min_strength,
                           grade, order, limit)
    if result is None:
        raise LexError("ARG")
    return result


def handle_report(args, registry):
    ensure_keys(args, (), ("top",))
    top_count = parse_int(args.get("top", "3"), 0, 20)
    return render_report(registry.all_entries(), top_count)


def dispatch(command, args, engine):
    """Return (lines, should_stop); exceptions are handled by the caller."""
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ANALYZE":
        return engine.analyze(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return handle_filter(args, engine.registry), False
    if command == "REPORT":
        return handle_report(args, engine.registry), False
    if command in ("EXIT", "QUIT"):
        if args:
            raise LexError("SYNTAX")
        return [], True
    raise LexError("SYNTAX")


def run():
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            command, args = tokenize(line)
            lines, stop = dispatch(command, args, engine)
            for item in lines:
                print(item)
            if stop:
                break
        except LexError as err:
            print("ERR " + err.code)
        except Exception:
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    sys.exit(run())
