"""stdin-to-stdout command router for Conquest Chronicles."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import DomainError
from journal import JournalLog
from lexer import LexError, bounded_int, command_of, require_arity, tokenize
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import render_filter, top_provinces


def dispatch(tokens, registry, engine, journal):
    """Translate one token stream into output lines or an error line."""
    command = command_of(tokens)
    args = tokens[1:]
    if command == "REGISTER":
        require_arity(args, 6)
        return [engine.register(args)]
    if command == "MUSTER":
        require_arity(args, 2)
        return [engine.muster(args)]
    if command == "MARCH":
        require_arity(args, 3)
        return [engine.march(args)]
    if command == "FILTER":
        return render_filter(registry, args)
    if command == "REPORT":
        if len(args) > 1:
            raise LexError("SYNTAX")
        limit = bounded_int(args[0], 1, 10) if args else 3
        ranked = top_provinces(registry, limit)
        return MetricsCalculator(registry).render(ranked)
    if command == "ROLLBACK":
        require_arity(args, 1)
        steps = bounded_int(args[0], 0, 10000)
        depth = journal.rollback(registry, steps)
        return ["OK ROLLBACK %d %d" % (steps, depth)]
    raise LexError("SYNTAX")


def run():
    """Read commands until EOF or an explicit quit token."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            tokens = tokenize(raw)
            word = command_of(tokens)
            if word in ("EXIT", "QUIT"):
                break
            lines = dispatch(tokens, registry, engine, journal)
        except (LexError, DomainError) as error:
            lines = ["ERR %s" % error.code]
        except Exception:
            lines = ["ERR INTERNAL"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(run())
