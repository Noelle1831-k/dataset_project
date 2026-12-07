"""CLI entry point: stdin line loop and top-level command table."""

import sys

import lexer
from ops import OperationEngine

EXIT_VERBS = ("EXIT", "QUIT")
STOP = object()


def route(engine, line):
    """Translate one raw line into output lines, or STOP for quit verbs."""
    tokens = lexer.tokenize(line)
    verb, args = lexer.split_verb(tokens)
    if verb is None:
        return []
    if verb in EXIT_VERBS:
        return STOP
    pairs, err = lexer.parse_pairs(args)
    if err is not None:
        return ["ERR SYNTAX"]
    ok, lines = engine.apply(verb, pairs)
    if not ok and not lines:
        return ["ERR SYNTAX"]
    return lines


def run(stdin, stdout):
    """Read the protocol stream until EOF or an explicit quit verb."""
    engine = OperationEngine()
    while True:
        line = stdin.readline()
        if line == "":
            break
        line = line.strip()
        if line == "":
            continue
        out = route(engine, line)
        if out is STOP:
            break
        for entry in out:
            stdout.write(entry + "\n")
        stdout.flush()
    return 0


def main():
    """Process entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
