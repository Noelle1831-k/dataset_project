"""Command router and stdin-to-stdout loop for the bookshelf engine."""

import sys

from journal import Journal
from lexer import parse_int, parse_kv, tokenize
from metrics import build_report
from ops import OperationEngine
from registry import Registry
from search import filter_books, leaderboard

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "FILTER", "LEADERBOARD", "REPORT", "ROLLBACK"}


def route(parts, registry, engine, journal):
    """Execute one parsed command and return output lines plus a stop flag."""
    if not parts:
        return [], False
    name = parts[0].upper()
    if name in ("EXIT", "QUIT"):
        return [], True
    if name not in COMMANDS:
        return ["ERR SYNTAX"], False
    if name == "REPORT":
        if len(parts) != 1:
            return ["ERR ARG"], False
        return build_report(registry, engine.counters()), False
    fields, error = parse_kv(parts[1:])
    if error:
        return [error], False
    if name == "REGISTER":
        return [engine.register(fields)], False
    if name == "UPDATE":
        return [engine.update(fields)], False
    if name == "REMOVE":
        return [engine.remove(fields)], False
    if name == "FILTER":
        rows, error = filter_books(registry.all_books(), fields)
        if error:
            return [error], False
        return ["FILTER %d" % len(rows)] + rows, False
    if name == "LEADERBOARD":
        rows, error = leaderboard(registry.all_books(), fields)
        if error:
            return [error], False
        return ["LEADERBOARD %d" % len(rows)] + rows, False
    steps, error = parse_int(fields.get("steps", ""), 1, 100, "steps")
    if error:
        return [error], False
    if set(fields.keys()) != {"steps"}:
        return ["ERR ARG"], False
    applied = journal.rollback(steps, engine.restore)
    if applied == 0:
        return ["ERR EMPTY"], False
    return ["OK ROLLBACK %d" % applied], False


def run(lines):
    """Process an iterable of text lines, returning printable output lines."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    output = []
    for raw in lines:
        parts = tokenize(raw)
        if not parts:
            continue
        result, stop = route(parts, registry, engine, journal)
        output.extend(result)
        if stop:
            break
    return output


def main():
    """Entry point reading until EOF; all protocol errors stay on stdout."""
    data = sys.stdin.read()
    output = run(data.splitlines())
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
