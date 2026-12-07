"""Table-driven command router and stdin -> stdout protocol loop."""
import sys

import lexer
from journal import JournalLog
from ops import OperationEngine
from registry import Registry


def dispatch(engine, tokens):
    """Route one tokenised line; return (output_lines, should_stop)."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return [], True
    table = {
        "REGISTER": engine.register,
        "VENDOR": engine.vendor,
        "RECOMMEND": engine.recommend,
        "BOOK": engine.book,
        "ROLLBACK": engine.rollback,
        "FILTER": engine.filter,
        "REPORT": engine.report,
    }
    handler = table.get(command)
    if handler is None:
        return ["ERR CMD"], False
    lines, err = handler(tokens[1:])
    if err is not None:
        return [err], False
    return lines, False


def run(stream):
    """Consume protocol lines until EXIT/QUIT/EOF and emit responses."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        tokens = lexer.split_tokens(raw)
        if not tokens:
            continue
        lines, stop = dispatch(engine, tokens)
        for line in lines:
            print(line)
        if stop:
            break


def main():
    """Entry point reading standard input."""
    run(sys.stdin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
