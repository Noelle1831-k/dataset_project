"""Travel Navigator stdin-to-stdout command router."""
import sys

from lexer import parse_command, parse_pairs, tokenize
from ops import OperationEngine
from registry import Registry


def dispatch(engine, command, pairs):
    """Route a decoded command to its domain operation."""
    handlers = {
        "ADD": engine.add,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "PLAN": engine.plan,
        "FILTER": engine.filter,
        "ROLLBACK": engine.rollback,
    }
    handler = handlers.get(command)
    if handler is None:
        return ["ERR COMMAND"]
    return handler(pairs)


def run(stream):
    """Consume lines until EXIT or EOF; every error keeps the process alive."""
    registry = Registry()
    engine = OperationEngine(registry)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        command, tail = parse_command(tokens)
        if command == "EXIT":
            if tail:
                print("ERR ARG")
                continue
            print("OK EXIT")
            return 0
        pairs = parse_pairs(tail)
        if pairs is None:
            print("ERR SYNTAX")
            continue
        try:
            lines = dispatch(engine, command, pairs)
        except Exception:
            lines = ["ERR INTERNAL"]
        for output in lines:
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
