"""Table-driven command router and stdin-to-stdout protocol loop."""
import sys
from lexer import LexError, normalize_code, parse_int_arg, parse_pairs
from metrics import compute_report, format_report
from ops import (OperationEngine, REGISTER_KEYS, ROLLBACK_KEYS, UPDATE_KEYS)
from search import rank_entities, render_leaderboard

REMOVE_KEYS = {"id"}
LEADERBOARD_KEYS = {"k", "region", "segment", "product", "min_score"}


def route(engine, tokens):
    """Dispatch one tokenized line; return text, or None to stop."""
    verb = tokens[0].upper()
    if verb in {"EXIT", "QUIT"}:
        if len(tokens) != 1:
            raise LexError("SYNTAX")
        return None
    if verb == "REGISTER":
        return engine.register(parse_pairs(tokens[1:], REGISTER_KEYS))
    if verb == "UPDATE":
        pairs = parse_pairs(tokens[1:], UPDATE_KEYS | {"id"})
        return engine.update(pairs)
    if verb == "REMOVE":
        return engine.remove(parse_pairs(tokens[1:], REMOVE_KEYS))
    if verb == "ROLLBACK":
        return engine.rollback(parse_pairs(tokens[1:], ROLLBACK_KEYS))
    if verb == "REPORT":
        if len(tokens) != 1:
            raise LexError("SYNTAX")
        return format_report(compute_report(engine.registry.entities(),
                                            engine.history_depth()))
    if verb == "LEADERBOARD":
        return leaderboard(engine, parse_pairs(tokens[1:], LEADERBOARD_KEYS))
    raise LexError("SYNTAX")


def leaderboard(engine, pairs):
    """Validate ranking options, then filter and render the top K."""
    limit = parse_int_arg(pairs.get("k", "5"), 1, 100)
    filters = {}
    for key in ("region", "segment", "product"):
        if key in pairs:
            filters[key] = normalize_code(pairs[key])
    if "min_score" in pairs:
        filters["min_score"] = parse_int_arg(pairs["min_score"], 0, 10000)
    rows = rank_entities(engine.registry, filters, limit)
    if not rows:
        raise ValueError("EMPTY")
    return render_leaderboard(rows)


def run():
    """Process lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            tokens = line.split()
            response = route(engine, tokens)
            if response is None:
                break
            print(response)
        except (LexError, ValueError) as error:
            print(f"ERR {getattr(error, 'code', str(error))}")
    return 0


if __name__ == "__main__":
    sys.exit(run())
