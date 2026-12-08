"""Table-driven stdin to stdout command loop for the character builder."""

import sys

from journal import JournalLog
from lexer import LexError, tokenize
from ops import EngineError, OperationEngine
from registry import Registry
from search import render_report


def dispatch(command, args, engine, registry):
    """Route a parsed command, returning output lines or a stop sentinel."""
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "CREATE":
        return engine.create(args), False
    if command == "TRAIN":
        return engine.train(args), False
    if command == "EQUIP":
        return engine.equip(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "INSPECT":
        return engine.inspect(args), False
    if command == "REPORT":
        return render_report(registry.all(), args), False
    raise EngineError("UNKNOWN", f"cmd={command}")


def format_error(exc):
    """Render a recoverable error with its stable code and optional detail."""
    detail = f" {exc.detail}" if exc.detail else ""
    return f"ERR {exc.code}{detail}".rstrip()


def run_stream(stream, output):
    """Consume commands until EOF or an explicit exit, never crashing."""
    registry = Registry()
    journal = JournalLog(registry)
    engine = OperationEngine(registry, journal)
    for raw in stream:
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            command, args = parsed
            lines, stop = dispatch(command, args, engine, registry)
            for line in lines:
                output.write(line + "\n")
            if stop:
                break
        except (LexError, EngineError) as exc:
            code = exc.args[0] if isinstance(exc, LexError) else exc.code
            detail = "" if isinstance(exc, LexError) else exc.detail
            output.write(f"ERR {code}{(' ' + detail) if detail else ''}\n")
        except Exception:
            output.write("ERR INTERNAL\n")
    return 0


def main():
    """Run the CLI and always return a clean process status."""
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
