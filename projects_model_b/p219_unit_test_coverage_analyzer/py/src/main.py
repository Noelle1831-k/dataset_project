"""stdin/stdout protocol loop for the coverage analyzer."""

import sys

from domain import DomainError
from ops import OperationEngine


def error_code(exc):
    """Extract a stable protocol code from an operation failure."""
    code = getattr(exc, "code", None)
    if code:
        return str(code)
    text = str(exc)
    if text in {"SYNTAX", "BAD_NUMBER", "RANGE", "BAD_ID", "BAD_STATUS", "NOT_FOUND"}:
        return text
    return "INTERNAL"


def process_line(engine, raw_line, emit):
    """Process one protocol line and write zero or more result lines."""
    tokens = engine.tokenize(raw_line)
    if not tokens:
        return False
    try:
        lines, stop = engine.execute(tokens)
    except (DomainError, ValueError) as exc:
        emit("ERR " + error_code(exc))
        return False
    except Exception:
        emit("ERR INTERNAL")
        return False
    for line in lines:
        emit(line)
    return stop


def run(stream_in, stream_out):
    """Consume the stream until EOF, EXIT or QUIT."""
    engine = OperationEngine()

    def emit(text):
        stream_out.write(text + "\n")

    for raw_line in stream_in:
        if process_line(engine, raw_line, emit):
            break
    return 0


def main():
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
