"""ScheduleSync stdin-to-stdout command loop."""
import sys

from lexer import parse_pairs, split_tokens
from ops import OperationEngine


def run_stream(stream):
    """Consume protocol lines, print responses, and return process status."""
    engine = OperationEngine()
    for raw_line in stream:
        tokens = split_tokens(raw_line)
        if not tokens:
            continue
        command = tokens[0]
        if command == "EXIT" or command == "QUIT":
            break
        pairs = parse_pairs(tokens[1:])
        if pairs is None:
            print("ERR SYNTAX")
            continue
        try:
            lines = engine.handle(command, pairs)
        except Exception:
            lines = ["ERR INTERNAL"]
        for line in lines:
            print(line)
    return 0


def main():
    """Run the engine against standard input until EXIT, QUIT, or EOF."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
