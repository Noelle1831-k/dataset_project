"""Battle Royale Blitz stdin-to-stdout command router."""
import sys

from domain import DomainError
from lexer import LexError, parse_line
from ops import BattleEngine


def dispatch(engine, command, args):
    """Route one validated command and report whether the loop stops."""
    if command in {"EXIT", "QUIT"}:
        if args:
            raise LexError("SYNTAX")
        return "", True
    if command == "INIT":
        return engine.init_match(args), False
    if command == "REGISTER":
        return engine.register(args), False
    if command == "ACT":
        return engine.act(args), False
    if command == "ZONE":
        return engine.zone(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "QUERY":
        return engine.query(args), False
    raise LexError("SYNTAX")


def run():
    """Consume protocol lines until EOF or a valid EXIT."""
    engine = BattleEngine()
    for raw in sys.stdin:
        try:
            parsed = parse_line(raw)
            if parsed is None:
                continue
            output, stop = dispatch(engine, parsed[0], parsed[1])
            if output:
                print(output)
            if stop:
                break
        except (LexError, DomainError) as error:
            print("ERR %s" % error.code)
        except Exception:
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    sys.exit(run())
