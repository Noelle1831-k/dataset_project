"""stdin-to-stdout command loop for the anomaly detector."""

import sys
from lexer import LexError, parse_pairs, split_tokens
from ops import OperationEngine


def run(stream, out):
    """Consume protocol lines until EOF, EXIT, or QUIT."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, tokens = split_tokens(line)
            if command in ("EXIT", "QUIT"):
                break
            pairs = parse_pairs(tokens)
            lines = engine.execute(command, pairs)
        except LexError as error:
            lines = ["ERR " + error.code]
        except Exception:
            lines = ["ERR SYNTAX"]
        out.write("\n".join(lines) + "\n")


def main():
    """Run the CLI with process standard streams."""
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
