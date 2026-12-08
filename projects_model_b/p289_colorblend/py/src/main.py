"""ColorBlend stdin-to-stdout command router."""

import sys

from lexer import LexError, parse_int, tokenize
from metrics import metric_bundle, render_aggregate, render_entity
from ops import OperationEngine, alert_tag
from registry import Registry
from search import filter_stops, leaderboard, render_ids


def route(engine, tokens):
    """Dispatch one tokenized command and return its output line."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "CREATE":
        return engine.create(args)
    if command == "UPDATE":
        return engine.update(args)
    if command == "REMOVE":
        return engine.remove(args)
    if command == "ROLLBACK":
        return engine.rollback(args)
    if command == "FILTER":
        chosen = filter_stops(engine.registry.values(), args)
        return "FILTER count=%d ids=%s" % (len(chosen), render_ids(chosen))
    if command == "LEADERBOARD":
        if len(args) != 1:
            raise LexError("BAD_ARITY")
        amount = parse_int(args[0], 0, 1000)
        top = leaderboard(engine.registry.values(), amount)
        return "LEADERBOARD count=%d ids=%s" % (len(top), render_ids(top))
    if command == "REPORT":
        if not args:
            return render_aggregate(metric_bundle(engine.registry.opacities()))
        if len(args) != 1:
            raise LexError("BAD_ARITY")
        entity = engine.registry.get(args[0])
        return render_entity(entity, alert_tag(entity))
    raise LexError("UNKNOWN_CMD")


def run(source):
    """Process every input line until EOF or an explicit quit token."""
    registry = Registry()
    engine = OperationEngine(registry)
    for raw in source:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        try:
            print(route(engine, tokens))
        except LexError as error:
            print("ERR " + error.code)
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
