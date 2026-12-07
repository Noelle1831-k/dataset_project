"""stdin-to-stdout entry point and command loop."""
import sys
from lexer import tokenize
from ops import OperationEngine


def run(stream, output):
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw_line in stream:
        line = raw_line.strip()
        if not line:
            continue
        parts = tokenize(line)
        try:
            lines, stop = engine.execute(parts)
        except Exception:
            lines, stop = ["ERR DOMAIN"], False
        for message in lines:
            output.write(message + "\n")
        if stop:
            break
    output.flush()


def main():
    """Keep process exit status at zero for protocol-level errors."""
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
