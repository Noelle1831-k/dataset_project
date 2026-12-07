"""Command router and stdin-to-stdout protocol loop."""

import sys

import search
from journal import Journal
from lexer import FieldError, TokenError, tokenize
from ops import OperationEngine
from registry import Registry

STOP_COMMANDS = ("EXIT", "QUIT")


def dispatch(engine, command, tokens):
    """Route one tokenized command to its handler and return output lines."""
    if command in STOP_COMMANDS:
        return ["__STOP__"]
    if command == "REGISTER":
        return engine.register(tokens)
    if command == "UPDATE":
        return engine.update(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "PROBE":
        return engine.probe(tokens)
    if command == "QUIZ":
        return engine.quiz(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    if command == "REPORT":
        return engine.report(tokens)
    if command == "INSPECT":
        return engine.inspect(tokens)
    if command == "FILTER":
        return search.run_filter(engine.registry, tokens)
    if command == "LEADERBOARD":
        return search.run_leaderboard(engine.registry, tokens)
    return ["ERR UNKNOWN_CMD"]


def run_stream(stream, out):
    """Read the protocol stream until EOF or an explicit exit verb."""
    engine = OperationEngine(Registry(), Journal())
    stop = False
    while not stop:
        raw = stream.readline()
        if raw == "":
            break
        try:
            parsed = tokenize(raw)
        except TokenError as exc:
            out.write(exc.code + "\n")
            continue
        if parsed is None:
            continue
        command, tokens = parsed
        try:
            lines = dispatch(engine, command, tokens)
        except FieldError as exc:
            lines = [exc.code]
        for line in lines:
            if line == "__STOP__":
                stop = True
                break
            out.write(line + "\n")
    return 0


def main(argv):
    """Program entry point; extra argv entries are ignored."""
    if len(argv) > 1:
        pass
    return run_stream(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main(sys.argv))
