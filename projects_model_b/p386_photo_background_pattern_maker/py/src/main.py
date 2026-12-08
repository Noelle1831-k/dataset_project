"""stdin -> stdout command loop for the background pattern engine."""
import sys

from lexer import tokenize
from ops import OperationEngine


def run_line(engine, raw):
    """Process one input line and return (output lines, stop flag)."""
    parts = tokenize(raw)
    if not parts:
        return [], False
    return engine.handle(parts)


def main():
    """Read lines until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop = run_line(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
