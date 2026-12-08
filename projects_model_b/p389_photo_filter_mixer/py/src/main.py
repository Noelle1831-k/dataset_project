"""stdin-to-stdout command router for the photo filter mixer."""

import sys
from lexer import clean_line, tokenize
from ops import OperationEngine


def dispatch(engine, tokens):
    """Route one tokenized command to its stateful operation."""
    command = tokens[0]
    if command == "DEFINE":
        return engine.define(tokens)
    if command == "LOAD":
        return engine.load(tokens)
    if command == "APPLY":
        return engine.apply(tokens)
    if command == "ADJUST":
        return engine.adjust(tokens)
    if command == "INSPECT":
        return engine.inspect(tokens)
    if command == "SEARCH":
        return engine.search(tokens)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    return ["ERR CMD"]


def run(stream, sink):
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in stream:
        text = clean_line(raw)
        if text is None:
            continue
        tokens = tokenize(text)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            break
        for line in dispatch(engine, tokens):
            sink.write(line + "\n")
    sink.flush()
    return 0


def main():
    """Process standard input with a deterministic exit status."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    raise SystemExit(main())
