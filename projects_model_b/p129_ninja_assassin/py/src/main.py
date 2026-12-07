"""stdin/stdout table router for the ninja assassination ledger."""
import sys

from lexer import LexError, tokenize
from metrics import run_report
from ops import OperationEngine
from search import run_filter, run_leaderboard


def route(engine, cmd, tokens):
    """Dispatch one parsed command and return (response lines, stop flag)."""
    if cmd in ("EXIT", "QUIT"):
        if tokens:
            raise LexError("SYNTAX")
        return [], True
    if cmd == "REGISTER":
        return engine.register(tokens), False
    if cmd == "UPDATE":
        return engine.update(tokens), False
    if cmd == "REMOVE":
        return engine.remove(tokens), False
    if cmd == "ROLLBACK":
        return engine.rollback(tokens), False
    if cmd == "FILTER":
        return run_filter(engine.registry.all(), tokens), False
    if cmd == "LEADERBOARD":
        return run_leaderboard(engine.registry.all(), tokens), False
    if cmd == "REPORT":
        if tokens:
            raise LexError("SYNTAX")
        return run_report(engine.registry.all(), engine.journal.depth()), False
    raise LexError("CMD")


def serve():
    """Read commands until EOF/EXIT; errors are responses, never crashes."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            cmd, tokens = tokenize(line)
            lines, stop = route(engine, cmd, tokens)
            for line in lines:
                print(line)
            if stop:
                break
        except LexError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")


if __name__ == "__main__":
    serve()
