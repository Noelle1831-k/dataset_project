"""stdin-to-stdout command router for Project Allocator."""
import sys

from lexer import command_of, tokenize
from ops import OperationEngine


def route(engine, command, tokens):
    """Dispatch one tokenized command to the operation engine."""
    if command == "INIT":
        return engine.init(tokens)
    if command == "ROLE":
        return engine.role(tokens)
    if command == "ASSIGN":
        return engine.assign(tokens)
    if command == "ADVANCE":
        return engine.advance(tokens)
    if command == "UNDO":
        return engine.undo(tokens)
    if command == "FILTER":
        return engine.filter(tokens)
    if command == "REPORT":
        return engine.report(tokens)
    return ["ERR CMD"]


def run_stream(stream, out):
    """Process lines until EOF or an explicit EXIT/QUIT."""
    engine = OperationEngine()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = command_of(tokens)
        if command in ("EXIT", "QUIT"):
            break
        lines = route(engine, command, tokens)
        for line in lines:
            out.write(line + "\n")
    return 0


def main():
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
