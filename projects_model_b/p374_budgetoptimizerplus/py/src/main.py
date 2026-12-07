"""Command table, error boundary and stdin-to-stdout engine loop."""
import sys

from lexer import LexError, parse_pairs, split_line, word
from metrics import calculate, render_report
from ops import OperationEngine
from registry import Registry
from journal import Journal
from search import filter_users, rank_users


def dispatch(engine, command, tokens):
    """Route one non-exit command, returning zero or more output lines."""
    pairs = parse_pairs(tokens[1:])
    if command == "REGISTER":
        return [engine.register(pairs)]
    if command == "BUDGET":
        return [engine.budget(pairs)]
    if command == "SPEND":
        return [engine.spend(pairs)]
    if command == "ROLLBACK":
        return [engine.rollback(pairs)]
    if command == "FILTER":
        return filter_users(engine.registry, pairs)
    if command == "REPORT":
        if set(pairs) != {"id"}:
            raise LexError("ARG")
        user_id = word(pairs["id"], 1, 12)
        user = engine.registry.get(user_id)
        return [render_report(user_id, calculate(engine.registry, user))]
    if command == "TOP":
        return rank_users(engine.registry, pairs)
    raise LexError("COMMAND")


def run(stream):
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            tokens = split_line(line)
            command = tokens[0].upper()
            if command in ("EXIT", "QUIT"):
                if len(tokens) != 1:
                    raise LexError("ARG")
                return 0
            for response in dispatch(engine, command, tokens):
                print(response)
        except LexError as exc:
            print("ERR {}".format(exc.code))
        except (ValueError, TypeError):
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
