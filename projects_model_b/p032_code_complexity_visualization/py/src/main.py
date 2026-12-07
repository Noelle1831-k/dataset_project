"""stdin-to-stdout command loop for the complexity engine."""
import sys

from lexer import LexError, split_line
from ops import OperationEngine


def run_stream(stream):
    """Read lines until EOF or an explicit exit token."""
    engine = OperationEngine()
    for raw in stream:
        if not raw.strip():
            continue
        try:
            command, pairs = split_line(raw)
            if command in ("EXIT", "QUIT"):
                break
            ok, lines = engine.execute(command, pairs)
        except LexError as exc:
            ok, lines = False, [f"ERR {exc.code}"]
        except Exception:
            ok, lines = False, ["ERR ARG"]
        for line in lines:
            print(line)
    return 0


def main():
    """CLI entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
