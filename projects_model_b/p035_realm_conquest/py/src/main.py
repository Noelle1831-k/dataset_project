"""Realm Conquest stdin/stdout command router."""

import sys

import lexer
import metrics
import ops
import registry
import search
from journal import Journal


def handle(line, state):
    """Dispatch one line and return (response, stop)."""
    parts = lexer.tokenize(line)
    if not parts:
        return None, False
    command = parts[0]
    args = lexer.parse_pairs(parts[1:])
    if args is None:
        return "ERR BAD_ARGS", False
    engine = state["engine"]
    if command == "INIT":
        return engine.init_realm(args), False
    if command == "RECRUIT":
        return engine.recruit(args), False
    if command == "MARCH":
        return engine.march(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return search.ArmySearch(state["registry"]).select(args), False
    if command == "REPORT":
        return metrics.MetricsCalculator(state["registry"]).report(args), False
    if command in ("EXIT", "QUIT"):
        if args:
            return "ERR BAD_ARGS", False
        return "OK EXIT", True
    return "ERR UNKNOWN_CMD", False


def main():
    """Run the line-oriented engine and always return status zero."""
    reg = registry.Registry()
    state = {"registry": reg,
             "engine": ops.OperationEngine(reg, Journal())}
    for raw in sys.stdin:
        response, stop = handle(raw, state)
        if response is not None:
            print(response)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
