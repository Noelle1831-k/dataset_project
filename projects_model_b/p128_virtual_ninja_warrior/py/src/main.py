"""Command table router and stdin-to-stdout session loop."""
import sys
from lexer import LexError, parse_ident, parse_int, parse_status, tokenize
from metrics import summarize
from ops import OperationEngine
from search import filter_roster, leaderboard


def dispatch(engine, line):
    """Execute one non-blank line, returning output lines and a stop flag."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "MOVE":
        return engine.move(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        if len(args) != 2:
            raise LexError("ARGS")
        minimum = parse_int(args[0], 0, 1000000000)
        wanted = parse_status(args[1])
        return filter_roster(engine.registry, minimum, wanted), False
    if command == "RANK":
        if len(args) != 1:
            raise LexError("ARGS")
        limit = parse_int(args[0], 1, 1000)
        return leaderboard(engine.registry, limit), False
    if command == "REPORT":
        if args:
            raise LexError("ARGS")
        return [summarize(engine.registry)], False
    raise LexError("UNKNOWN_CMD")


def run():
    """Consume standard input until EOF or an explicit quit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            lines, stop = dispatch(engine, line)
        except LexError as error:
            print(f"ERR {error.code}")
            continue
        for output in lines:
            print(output)
        if stop:
            break


if __name__ == "__main__":
    run()
