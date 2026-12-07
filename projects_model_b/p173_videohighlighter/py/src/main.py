"""stdin-to-stdout command loop for the VideoHighlighter engine."""

import sys

from lexer import tokenize
from ops import OperationEngine


def run_lines(lines):
    """Consume an iterable of input lines and return canonical output lines."""
    engine = OperationEngine()
    output = []
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                output.append("ERR SYNTAX")
                continue
            break
        output.extend(engine.dispatch(tokens))
    return output


def main():
    """Read the protocol stream until EOF or a clean EXIT/QUIT."""
    output = run_lines(sys.stdin)
    for line in output:
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
