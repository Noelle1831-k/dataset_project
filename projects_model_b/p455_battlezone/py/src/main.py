"""BattleZone stdin/stdout command loop."""
import sys

import lexer
from ops import OperationEngine


def run(lines, out):
    """Process lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in lines:
        tokens = lexer.split_line(raw)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) > 1:
                out.append("ERR BAD_ARG")
                continue
            out.append("OK EXIT")
            return 0
        if command not in lexer.COMMANDS:
            out.append("ERR UNKNOWN_CMD")
            continue
        for result in engine.execute(command, tokens):
            out.append(result)
    return 0


def main():
    """Run the CLI and flush accumulated canonical output."""
    output = []
    status = run(sys.stdin, output)
    for line in output:
        print(line)
    return status


if __name__ == "__main__":
    raise SystemExit(main())
