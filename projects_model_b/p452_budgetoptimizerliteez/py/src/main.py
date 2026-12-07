"""Table-driven stdin/stdout command router and process loop."""
import sys

from lexer import LexError, tokenize
from metrics import report_lines
from ops import OperationEngine
from search import filter_budgets


def build_engine():
    """Create the stateful engine used by one CLI process."""
    return OperationEngine()


def dispatch(engine, command, tokens):
    """Route one command and return `(ok, output_lines)`."""
    if command == "CREATE":
        return engine.create(tokens)
    if command == "SPEND":
        return engine.spend(tokens)
    if command == "UPDATE":
        return engine.update(tokens)
    if command == "REMOVE":
        return engine.remove(tokens)
    if command == "FILTER":
        return filter_budgets(engine.repo, tokens)
    if command == "REPORT":
        if tokens:
            return False, ["ERR SYNTAX"]
        return True, report_lines(engine.repo)
    if command == "ROLLBACK":
        return engine.rollback(tokens)
    return False, ["ERR SYNTAX"]


def run():
    """Consume lines until EOF or an explicit exit command."""
    engine = build_engine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parts = tokenize(line)
        command = parts[0].upper()
        if command in {"EXIT", "QUIT", "EOF"}:
            if len(parts) > 1:
                print("ERR SYNTAX")
            break
        try:
            _, lines = dispatch(engine, command, parts[1:])
        except LexError as exc:
            lines = [f"ERR {exc.code}"]
        except ValueError:
            lines = ["ERR ARG"]
        for output in lines:
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
