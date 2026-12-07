"""stdin/stdout command router for the support-ticket engine."""
import sys
from lexer import parse_line
from registry import TicketRegistry
from journal import JournalLog
from ops import OperationEngine
from search import apply_filter, leaderboard


def handle(engine, command, pairs):
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "UPDATE":
        return engine.update(pairs)
    if command == "REMOVE":
        return engine.remove(pairs)
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    if command == "INSPECT":
        return engine.inspect(pairs)
    if command == "FILTER":
        return apply_filter(engine.registry, pairs)
    if command == "LEADERBOARD":
        return leaderboard(engine.registry, pairs)
    return ["ERR COMMAND"]


def main():
    registry = TicketRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        command, pairs, error = parse_line(line)
        if error == "EMPTY":
            continue
        if command in ("EXIT", "QUIT"):
            break
        if error is not None or pairs is None:
            print("ERR " + (error or "SYNTAX"))
            continue
        for output in handle(engine, command, pairs):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
