"""Branching table router and the stdin -> stdout engine loop."""
import sys

from lexer import SYM_RE, decode_bound, decode_symptoms, tokenize
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import SORT_ORDERS, analyze, filter_conditions
from metrics import build_report


class Session:
    """One engine instance holding the repository and its history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.registry, self.journal)


def handle_filter(session, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    low = decode_bound(args[0], 0, 100)
    high = decode_bound(args[1], 0, 100)
    if low is None or high is None:
        return ["ERR VALUE"]
    if low > high:
        return ["ERR BAD_RANGE"]
    symptom = args[2]
    if symptom != "*" and not SYM_RE.match(symptom):
        return ["ERR SYNTAX"]
    order = args[3]
    if order not in SORT_ORDERS:
        return ["ERR BAD_ARG"]
    return filter_conditions(session.registry, low, high, symptom, order)


def handle_analyze(session, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    query = decode_symptoms(args[0])
    if query is None:
        return ["ERR SYNTAX"]
    return analyze(session.registry, set(query))


def dispatch(session, tokens):
    """Return (lines, stop) for one tokenized input line."""
    verb = tokens[0]
    args = tokens[1:]
    if verb in ("EXIT", "QUIT"):
        return [], True
    if verb == "REGISTER":
        return session.ops.register(args), False
    if verb == "UPDATE":
        return session.ops.update(args), False
    if verb == "REMOVE":
        return session.ops.remove(args), False
    if verb == "ANALYZE":
        return handle_analyze(session, args), False
    if verb == "FILTER":
        return handle_filter(session, args), False
    if verb == "ROLLBACK":
        return session.ops.rollback(args), False
    if verb == "REPORT":
        if args:
            return ["ERR SYNTAX"], False
        return build_report(session.registry), False
    return ["ERR UNKNOWN_CMD"], False


def main():
    session = Session()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        lines, stop = dispatch(session, tokens)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
