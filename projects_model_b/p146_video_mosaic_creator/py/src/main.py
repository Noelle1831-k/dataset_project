"""Command router and the stdin -> stdout protocol loop."""

import sys

import journal
import lexer
import ops
import registry

STOP_COMMANDS = ("EXIT", "QUIT")


def route(engine, line):
    """Map one raw line to output lines plus a stop flag."""
    tokens = lexer.tokenize(line)
    if not tokens:
        return [], False
    command, known = lexer.decode_command(tokens[0])
    if not known:
        return ["ERR UNKNOWN"], False
    if command in STOP_COMMANDS:
        return [], True
    args = tokens[1:]
    if command == "REGISTER":
        return engine.register(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "GRID":
        return engine.grid(args), False
    if command == "LAYER":
        return engine.layer(args), False
    if command == "FILTER":
        return engine.filter(args), False
    if command == "RENDER":
        return engine.render(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    return ["ERR UNKNOWN"], False


def run(stream):
    """Read protocol lines until EOF or an explicit exit command."""
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    while True:
        line = stream.readline()
        if line == "":
            break
        lines, stop = route(engine, line)
        for text in lines:
            print(text)
        if stop:
            break


def main():
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
