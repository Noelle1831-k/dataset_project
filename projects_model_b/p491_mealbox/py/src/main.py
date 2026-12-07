import sys

try:
    from .domain import DomainError
    from .journal import JournalLog
    from .lexer import expect, parse_code, parse_int, parse_plan, parse_qty, tokenize
    from .ops import OperationEngine
    from .registry import Registry
    from .search import leaderboard
except ImportError:
    from domain import DomainError
    from journal import JournalLog
    from lexer import expect, parse_code, parse_int, parse_plan, parse_qty, tokenize
    from ops import OperationEngine
    from registry import Registry
    from search import leaderboard


def dispatch(tokens, engine):
    """Route one tokenized command and return output lines."""
    command = tokens[0]
    if command == "REGISTER":
        expect(tokens, 4)
        return engine.register(parse_code(tokens[1]), parse_plan(tokens[2]), parse_int(tokens[3], 10000, 99999))
    if command == "CATALOG":
        expect(tokens, 6)
        return engine.catalog(
            parse_code(tokens[1]),
            parse_code(tokens[2]),
            parse_int(tokens[3], 100, 10000),
            parse_int(tokens[4], 5, 120),
            parse_int(tokens[5], 1, 127),
        )
    if command == "SELECT":
        expect(tokens, 4)
        return engine.select(parse_code(tokens[1]), parse_code(tokens[2]), parse_qty(tokens[3]))
    if command == "CANCEL":
        expect(tokens, 3)
        return engine.cancel(parse_code(tokens[1]), parse_code(tokens[2]))
    if command == "SCHEDULE":
        expect(tokens, 4)
        return engine.schedule(parse_code(tokens[1]), parse_int(tokens[2], 0, 6), parse_int(tokens[3], 0, 3))
    if command == "LEADERBOARD":
        expect(tokens, 2)
        return leaderboard(engine.registry, parse_int(tokens[1], 1, 5))
    if command == "ROLLBACK":
        expect(tokens, 2)
        return engine.rollback(parse_code(tokens[1]))
    raise DomainError("SYNTAX")


def main():
    """Read a deterministic protocol stream from stdin until EOF or EXIT."""
    registry = Registry()
    engine = OperationEngine(registry, JournalLog())
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            break
        line = raw.strip()
        if not line:
            continue
        tokens = tokenize(line)
        if tokens[0] in ("EXIT", "QUIT"):
            break
        try:
            for output in dispatch(tokens, engine):
                print(output)
        except DomainError as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
