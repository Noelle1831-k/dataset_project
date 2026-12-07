"""stdin/stdout command router and recoverable CLI loop."""
import sys
from domain import DomainError
from lexer import LexError, tokenize
from ops import OperationEngine


def dispatch(engine, tokens):
    """Route one tokenized command to its stateful operation."""
    command = tokens[0]
    body = tokens[1:]
    if command == "IMPORT":
        return engine.handle_import(body)
    if command == "PLACE":
        return engine.handle_place(body)
    if command == "MODIFY":
        return engine.handle_modify(body)
    if command == "REMOVE":
        return engine.handle_remove(body)
    if command == "ROLLBACK":
        return engine.handle_rollback(body)
    if command == "FILTER":
        return engine.handle_filter(body)
    if command == "REPORT":
        return engine.handle_report(body)
    raise LexError("SYNTAX")


def run():
    """Consume lines until EOF or an explicit exit token."""
    engine = OperationEngine()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                print("ERR SYNTAX")
                continue
            return 0
        try:
            for line in dispatch(engine, tokens):
                print(line)
        except (LexError, DomainError) as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR STATE")
    return 0


if __name__ == "__main__":
    sys.exit(run())
