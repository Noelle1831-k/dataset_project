"""Turbo Rally stdin/stdout router and process entry point."""

import sys

from lexer import LexError, decode_id, decode_pairs, split_line
from registry import Registry
from journal import Journal
from ops import OperationEngine
from search import query, leaderboard
from metrics import report_lines


def dispatch(command, tokens, registry, engine):
    """Route one parsed command and return its output lines."""
    if command in {"QUIT", "EXIT"}:
        if tokens:
            raise LexError("SYNTAX")
        return [], True
    params = decode_pairs(tokens)
    if command == "REGISTER":
        return engine.register(params), False
    if command == "TUNE":
        return engine.tune(params), False
    if command == "RUN":
        return engine.run(params), False
    if command == "QUERY":
        return query(registry, params), False
    if command == "LEADERBOARD":
        return leaderboard(registry, params), False
    if command == "ROLLBACK":
        return engine.rollback(params), False
    if command == "REPORT":
        if set(params.keys()) != {"id"}:
            raise LexError("BAD_KEY")
        ident = decode_id(params["id"])
        car = registry.get(ident)
        if car is None:
            raise LexError("UNKNOWN_ID")
        return report_lines(car, registry), False
    raise LexError("UNKNOWN_CMD")


def serve(text):
    """Feed protocol text through the engine, returning the complete output."""
    registry = Registry()
    journal = Journal(registry)
    engine = OperationEngine(registry, journal)
    lines = []
    for raw in text.splitlines():
        if not raw.strip():
            continue
        try:
            command, tokens = split_line(raw)
            output, stop = dispatch(command, tokens, registry, engine)
            lines.extend(output)
            if stop:
                break
        except LexError as error:
            lines.append("ERR %s" % error.code)
        except (ValueError, IndexError, KeyError):
            lines.append("ERR INTERNAL")
    return "\n".join(lines) + ("\n" if lines else "")


def main():
    """Read all standard input and print the deterministic transcript."""
    data = sys.stdin.read()
    sys.stdout.write(serve(data))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
