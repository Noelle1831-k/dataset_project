"""Table-driven command router and the stdin to stdout session loop."""

import sys

import lexer
from ops import OperationEngine


def emit(handle, lines):
    """Write each pre-rendered protocol line with a trailing newline."""
    for line in lines:
        handle.write(line + "\n")


def run(stream=None, handle=None):
    """Consume every input line, dispatching verbs until stop or EOF."""
    engine = OperationEngine()
    sink = handle if handle is not None else sys.stdout
    for raw in lexer.read_lines(stream):
        verb, args = lexer.split_line(raw)
        if not verb:
            continue
        outcome = engine.handle(verb, args)
        emit(sink, outcome.lines)
        if outcome.stop:
            break
    sink.flush()
    return 0


def main():
    """Entry point returning the process exit status."""
    return run()


if __name__ == "__main__":
    sys.exit(main())
