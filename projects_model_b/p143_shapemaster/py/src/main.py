"""ShapeMaster table router and stdin-to-stdout protocol loop."""
import sys

import metrics
import search
from lexer import LexError, decode_pairs, split_line
from ops import OperationEngine


def dispatch(command, pairs, engine):
    """Route one decoded command and return (text, should_stop)."""
    if command == "DEFINE":
        return engine.define(pairs), False
    if command == "UPDATE":
        return engine.update(pairs), False
    if command == "REMOVE":
        return engine.remove(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    if command == "FILTER":
        return search.render_filter(engine.registry.shapes(), pairs), False
    if command == "REPORT":
        return metrics.render_report(engine.registry.shapes()), False
    raise LexError("UNKNOWN_CMD")


def run_stream(stream):
    """Consume commands until EXIT, QUIT or EOF."""
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            command, parts = split_line(line)
            if command in ("EXIT", "QUIT"):
                break
            pairs = decode_pairs(parts)
            text, stop = dispatch(command, pairs, engine)
            print(text)
            if stop:
                break
        except LexError as error:
            print("ERR {}".format(error.code))
        except (ValueError, IndexError):
            print("ERR BAD_ARG")
    return 0


def main():
    """CLI entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
