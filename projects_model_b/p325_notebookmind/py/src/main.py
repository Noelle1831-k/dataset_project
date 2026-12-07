"""NotebookMind command router and stdin -> stdout CLI loop."""
import sys

from lexer import tokenize
from ops import OperationEngine
from registry import err_line
from search import run_board, run_find


def dispatch(engine, verb, fields):
    """Route one tokenized line; returns (output_lines, stop_flag)."""
    if verb in ("EXIT", "QUIT"):
        if fields:
            return [err_line("ARG")], True
        return [], True
    if verb == "FIND":
        return run_find(engine.registry, fields), False
    if verb == "BOARD":
        return run_board(engine.registry, fields), False
    return engine.handle(verb, fields), False


def run_stream(instream):
    """Consume commands until EXIT, QUIT or EOF and print canonical lines."""
    engine = OperationEngine()
    for raw in instream:
        text = raw.strip()
        if not text:
            continue
        verb, fields = tokenize(text)
        if not verb:
            print(err_line("SYNTAX"))
            continue
        lines, stop = dispatch(engine, verb, fields)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    """CLI entry point."""
    return run_stream(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
