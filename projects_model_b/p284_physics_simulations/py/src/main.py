"""Command router and stdin-to-stdout line-protocol loop."""
import sys

import lexer
import metrics
import search
from domain import (DomainError, FIELDS, LIMITS, MAX_BODIES, STATUS_NAMES,
                    ST_BAD_ARG, ST_UNKNOWN, make_body)
from lexer import LexError
from ops import OperationEngine


def decode_body(args):
    """Decode the full REGISTER payload and apply entity invariants."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("id",) + FIELDS, ("id",) + FIELDS)
    ident = lexer.parse_id(pairs["id"])
    values = [lexer.scalar(pairs, name, *LIMITS[name]) for name in FIELDS]
    return make_body(ident, *values)


def handle_register(args, engine):
    """Create one body and echo its canonical state."""
    body = decode_body(args)
    engine.register(body)
    return metrics.body_line(body).replace("BODY", "OK REGISTER", 1)


def handle_update(args, engine):
    """Patch one body after strict field-level syntax and range checks."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("id",) + FIELDS, ("id",))
    ident = lexer.parse_id(pairs["id"])
    changes = {}
    for name in FIELDS:
        if name in pairs:
            changes[name] = lexer.scalar(pairs, name, *LIMITS[name])
    revised = engine.update(ident, changes)
    return metrics.body_line(revised).replace("BODY", "OK UPDATE", 1)


def handle_remove(args, engine):
    """Remove an existing body by its identifier."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("id",), ("id",))
    ident = lexer.parse_id(pairs["id"])
    engine.remove(ident)
    return "OK REMOVE id=" + ident


def handle_step(args, engine):
    """Decode a gravity step and advance every body atomically."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("ticks", "g"), ("ticks",))
    ticks = lexer.scalar(pairs, "ticks", 1, 1000)
    gravity = lexer.scalar(pairs, "g", -1000, 1000, 0)
    bodies = engine.step(ticks, gravity)
    return ("OK STEP ticks=" + str(ticks) + " g=" + str(gravity) +
            " bodies=" + str(bodies) + " time=" + str(engine.time))


def handle_rollback(args, engine):
    """Restore a bounded snapshot and report the remaining journal size."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("n",), ("n",))
    count = lexer.scalar(pairs, "n", 1, 64)
    bodies = engine.rollback(count)
    return ("OK ROLLBACK n=" + str(count) + " bodies=" + str(bodies) +
            " time=" + str(engine.time) + " rev=" + str(engine.history_size()))


def filter_spec(pairs):
    """Translate optional FILTER assignments into checked predicate ranges."""
    spec = {}
    for name, bounds in search.FILTER_LIMITS.items():
        for edge in ("min", "max"):
            key = name + "_" + edge
            if key in pairs:
                spec[key] = lexer.scalar(pairs, key, *bounds)
    for name in ("mass", "x", "v", "q"):
        low = spec.get(name + "_min")
        high = spec.get(name + "_max")
        if low is not None and high is not None and low > high:
            raise DomainError(ST_BAD_ARG, "inverted range")
    return spec


def handle_filter(args, engine):
    """Run filtering/ranking and emit a header followed by ITEM rows."""
    pairs = lexer.parse_pairs(args)
    allowed = tuple(name + edge for name in search.FILTER_LIMITS
                    for edge in ("_min", "_max")) + ("sort", "desc", "limit")
    lexer.select_keys(pairs, allowed, ())
    spec = filter_spec(pairs)
    sort_key = lexer.literal(pairs, "sort", search.SORT_KEYS, "id")
    descending = lexer.scalar(pairs, "desc", 0, 1, 0)
    limit = lexer.scalar(pairs, "limit", 0, MAX_BODIES, MAX_BODIES)
    matched, visible = search.select_bodies(
        engine.registry.all_bodies(), spec, sort_key, descending, limit)
    lines = ["FILTER matched=" + str(matched) + " returned=" + str(len(visible))]
    lines.extend(metrics.item_line(body) for body in visible)
    return "\n".join(lines)


def handle_report(args, engine):
    """Render a single-body detailed row or a whole-state statistical row."""
    pairs = lexer.parse_pairs(args)
    lexer.select_keys(pairs, ("id",), ())
    if "id" in pairs:
        ident = lexer.parse_id(pairs["id"])
        return metrics.body_line(engine.registry.get(ident))
    stats = metrics.summarize(engine.registry.all_bodies(),
                              engine.steps, engine.time)
    return metrics.report_line(stats)


HANDLERS = {
    "REGISTER": handle_register,
    "UPDATE": handle_update,
    "REMOVE": handle_remove,
    "STEP": handle_step,
    "ROLLBACK": handle_rollback,
    "FILTER": handle_filter,
    "REPORT": handle_report,
}


def dispatch(command, args, engine):
    """Route one protocol line, returning text or raising a typed error."""
    handler = HANDLERS.get(command)
    if handler is None:
        raise DomainError(ST_UNKNOWN, "unknown command")
    return handler(args, engine)


def main():
    """Consume protocol lines until EOF/EXIT and never fail on user input."""
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            tokens = lexer.tokenize(raw)
            if not tokens:
                continue
            command = tokens[0].upper()
            if command in ("EXIT", "QUIT"):
                break
            text = dispatch(command, tokens[1:], engine)
            if text:
                print(text)
        except LexError as exc:
            print("ERR " + exc.code)
        except DomainError as exc:
            print("ERR " + STATUS_NAMES.get(exc.code, "ARG"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
