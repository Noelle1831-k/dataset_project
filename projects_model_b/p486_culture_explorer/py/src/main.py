"""Culture Explorer CLI: stdin line loop and branch command router."""
import sys
from lexer import STOP, tokenize, command_of
from domain import CultureItem
from registry import Registry
from journal import Journal
from ops import OperationEngine
from search import filter_items, leaderboard
from metrics import report, inspect

def handle(tokens, registry, engine, journal):
    """Dispatch one tokenized command; return (lines, stop)."""
    command = command_of(tokens)
    args = tokens[1:]
    if command in STOP:
        return [], True
    if command == "REGISTER":
        return [engine.register(args)], False
    if command == "UPDATE":
        return [engine.update(args)], False
    if command == "REMOVE":
        return [engine.remove(args)], False
    if command == "ROLLBACK":
        return [engine.rollback(args)], False
    if command == "FILTER":
        return filter_items(registry, args), False
    if command == "LEADERBOARD":
        return leaderboard(registry, args), False
    if command == "REPORT":
        return [report(registry)] if not args else ["ERR SYNTAX"], False
    if command == "INSPECT":
        return [inspect(registry, args)], False
    return ["ERR SYNTAX"], False

def run():
    """Read commands until EOF or an explicit stop word."""
    registry = Registry()
    journal = Journal()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, stop = handle(tokens, registry, engine, journal)
        for line in lines:
            print(line)
        if stop:
            break
    return 0

if __name__ == "__main__":
    sys.exit(run())
