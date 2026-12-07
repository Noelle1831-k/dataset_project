"""CLI entrypoint: stdin line loop and command routing."""

import sys
import lexer
import registry
import journal
import ops


def run(lines):
    """Consume protocol lines until EXIT, QUIT, or EOF."""
    store = registry.AthleteRegistry()
    history = journal.JournalLog()
    engine = ops.OperationEngine(store, history)
    for raw in lines:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        try:
            output, stop = engine.execute(tokens)
        except (ValueError, TypeError, KeyError, IndexError):
            output = ["ERR SYNTAX"]
            stop = False
        for line in output:
            print(line)
        if stop:
            break
    return 0


def main():
    """Read an entire stdin stream and execute the deterministic protocol."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
