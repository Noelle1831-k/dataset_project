"""ExpenseAnalyzer stdin-to-stdout command loop."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import journal
import lexer
import ops
import registry


def run(source, sink):
    """Read commands until EOF/EXIT/QUIT and write canonical response lines."""
    store = registry.Registry()
    history = journal.JournalLog()
    engine = ops.OperationEngine(store, history)
    for raw in source:
        if not raw.strip():
            continue
        try:
            command, args = lexer.decode(raw)
        except lexer.LexError as exc:
            sink.write("ERR " + exc.code + "\n")
            continue
        if command == "EXIT" or command == "QUIT":
            if args:
                sink.write("ERR ARGS\n")
                continue
            break
        for line in engine.execute(command, args):
            sink.write(line + "\n")
    return 0


def main():
    """Process standard input and always terminate with status zero."""
    status = run(sys.stdin, sys.stdout)
    return status


if __name__ == "__main__":
    sys.exit(main())
