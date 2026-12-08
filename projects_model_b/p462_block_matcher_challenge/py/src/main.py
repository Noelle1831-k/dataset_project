"""Table-driven stdin/stdout router for the block matcher CLI."""
import sys

from lexer import CliError, require_no_fields, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine


def dispatch(engine, tokens):
    """Route one tokenized command; return (output_line, should_stop)."""
    command = tokens[0].upper()
    if command == "INIT":
        return engine.initialize(tokens), False
    if command == "SWAP":
        return engine.swap(tokens), False
    if command == "UNDO":
        return engine.undo(tokens), False
    if command == "FILTER":
        return engine.filter_color(tokens), False
    if command == "HISTORY":
        return engine.history(tokens), False
    if command == "REPORT":
        require_no_fields(tokens)
        if not engine.repository.has_game():
            raise CliError("ERR NO_GAME")
        return MetricsCalculator(engine.repository).render(), False
    if command in ("EXIT", "QUIT"):
        require_no_fields(tokens)
        return "OK BYE", True
    raise CliError("ERR UNKNOWN")


def run(lines):
    """Consume an iterable of protocol lines and print canonical responses."""
    engine = OperationEngine()
    for raw_line in lines:
        if not raw_line.strip():
            continue
        try:
            output, stop = dispatch(engine, tokenize(raw_line))
            print(output)
        except CliError as error:
            print(error.code)
            continue
        if stop:
            break
    return 0


def main():
    """Read standard input until EOF or an explicit exit command."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
