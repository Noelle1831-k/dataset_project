"""CLI table router and deterministic stdin-to-stdout loop."""
import sys
from domain import DomainError
from journal import JournalLog
from lexer import LexError, lex_line
from ops import OperationEngine
from registry import Registry
from search import filter_athletes, leaderboard


def dispatch(verb, args, registry, engine):
    """Route one lexical command and return output lines plus stop flag."""
    if verb in ("EXIT", "QUIT"):
        if args:
            raise LexError("SYNTAX")
        return [], True
    if verb == "REGISTER":
        return engine.register(args), False
    if verb == "RECRUIT":
        return engine.recruit(args), False
    if verb == "TRAIN":
        return engine.train(args), False
    if verb == "MATCH":
        return engine.match(args), False
    if verb == "FILTER":
        return filter_athletes(registry, args), False
    if verb == "LEADERBOARD":
        return leaderboard(registry, args), False
    if verb == "ROLLBACK":
        return engine.rollback(args), False
    raise LexError("SYNTAX")


def run():
    """Consume stdin until EOF or an explicit stop command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw_line in sys.stdin:
        try:
            verb, args = lex_line(raw_line)
            if not verb:
                continue
            lines, stop = dispatch(verb, args, registry, engine)
            for line in lines:
                print(line)
            if stop:
                break
        except (LexError, DomainError) as error:
            print("ERR " + error.code)
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
