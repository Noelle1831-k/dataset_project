"""Command router and stdin-to-stdout protocol loop."""
import sys

from domain import SCORE_MAX
from journal import create_journal
from lexer import ParseError, parse_command
from metrics import render_report
from ops import OperationEngine
from registry import build_registry
from search import apply_filter


def dispatch(engine, command, tokens):
    """Route one parsed command, returning output lines and a stop flag."""
    if command == "REGISTER":
        return engine.register(tokens), False
    if command == "SAMPLE":
        return engine.sample(tokens), False
    if command == "UPDATE":
        return engine.update(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "FILTER":
        return apply_filter(engine.registry, tokens), False
    if command == "REPORT":
        return render_report(engine.registry, tokens), False
    if command == "ROLLBACK":
        return engine.rollback(tokens), False
    if command == "EXIT":
        if tokens:
            raise ParseError("BAD_ARG")
        return [], True
    raise ParseError("UNKNOWN_CMD")


def run(stream, out):
    """Consume the protocol until EOF or an accepted EXIT."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, tokens = parse_command(line)
            lines, stop = dispatch(engine, command, tokens)
        except (ParseError, ValueError) as exc:
            code = getattr(exc, "code", None) or str(exc) or "BAD_ARG"
            lines, stop = [f"ERR {code}"], False
        for line_out in lines:
            out.write(line_out + "\n")
        if stop:
            break
    return 0


def main():
    """Process entry point; all protocol errors remain non-fatal."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    main()
