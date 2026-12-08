"""stdin-to-stdout line protocol loop for the batch image resizer."""
import sys

from lexer import tokenize
from ops import OperationEngine


def run_lines(lines):
    """Process all input lines, stopping cleanly on EXIT, QUIT, or EOF."""
    engine = OperationEngine()
    outputs = []
    for raw in lines:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            break
        outputs.append(engine.execute(tokens))
    return outputs


def main():
    """Read standard input and print one result line per command."""
    lines = sys.stdin.read().splitlines()
    for line in run_lines(lines):
        if line:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
