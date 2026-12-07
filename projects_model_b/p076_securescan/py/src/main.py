"""SecureScan command router and stdin-to-stdout line loop."""
import sys

from journal import JournalLog
from lexer import tokenize
from metrics import handle_report
from ops import OperationEngine
from registry import Registry
from search import handle_filter, handle_leaderboard


def build_dispatch():
    """Wire the registry, journal and operation engine into a router."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)

    def dispatch(tokens):
        command = tokens[0]
        if command == "REGISTER":
            return engine.register(tokens)
        if command == "UPDATE":
            return engine.update(tokens)
        if command == "REMOVE":
            return engine.remove(tokens)
        if command == "ROLLBACK":
            return engine.rollback(tokens)
        if command == "FILTER":
            return handle_filter(registry, tokens)
        if command == "LEADERBOARD":
            return handle_leaderboard(registry, tokens)
        if command == "REPORT":
            return handle_report(registry, tokens)
        if command == "EXIT" or command == "QUIT":
            if len(tokens) > 1:
                return "SYNTAX", None
            return "STOP", None
        return "UNKNOWN", None

    return dispatch


def run(stream):
    """Consume lines, emit one or more canonical output lines per command."""
    dispatch = build_dispatch()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        err, payload = dispatch(tokens)
        if err == "STOP":
            break
        if err is not None:
            print("ERR %s" % err)
        elif isinstance(payload, list):
            for line in payload:
                print(line)
        elif payload is not None:
            print(payload)
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
