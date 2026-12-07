"""Predicate filtering, range checks and deterministic risk ranking."""
from lexer import LexError, check_args, parse_id, parse_int, parse_status, parse_word

FILTER_KEYS = {"field", "value", "min_score", "max_score", "status", "category", "severity"}
PAIR_FIELDS = {"category", "status", "severity", "source", "alert"}


def _parse_pair(field, value):
    """Decode the value for a paired field/value filter."""
    if field == "category":
        return parse_word(value).upper()
    if field == "status":
        return parse_status(value)
    if field == "severity":
        return parse_int(value, 1, 5)
    if field == "source":
        return parse_word(value).lower()
    if field == "alert":
        return parse_int(value, 0, 1)
    raise LexError("VALUE")


def _matches(threat, predicates):
    """Apply every predicate with short-circuit AND semantics."""
    for field, expected in predicates:
        if field == "category" and threat.category != expected:
            return False
        if field == "status" and threat.status != expected:
            return False
        if field == "severity" and threat.severity != expected:
            return False
        if field == "source" and threat.source != expected:
            return False
        if field == "alert" and (1 if threat.alert else 0) != expected:
            return False
        if field == "min_score" and threat.score < expected:
            return False
        if field == "max_score" and threat.score > expected:
            return False
    return True


def apply_filter(registry, args):
    """Validate FILTER arguments and return ascending-id matching threats."""
    check_args(args, FILTER_KEYS, ())
    if ("field" in args) != ("value" in args):
        raise LexError("ARG_MISSING")
    predicates = []
    if "field" in args:
        field = args["field"].lower()
        if field not in PAIR_FIELDS:
            raise LexError("VALUE")
        for explicit in ("category", "status", "severity"):
            if field == explicit and explicit in args:
                raise LexError("FILTER_CONFLICT")
        predicates.append((field, _parse_pair(field, args["value"])))
    if "category" in args:
        predicates.append(("category", parse_word(args["category"]).upper()))
    if "status" in args:
        predicates.append(("status", parse_status(args["status"])))
    if "severity" in args:
        predicates.append(("severity", parse_int(args["severity"], 1, 5)))
    if "min_score" in args:
        predicates.append(("min_score", parse_int(args["min_score"], 0, 20000)))
    if "max_score" in args:
        predicates.append(("max_score", parse_int(args["max_score"], 0, 20000)))
    low = next((v for f, v in predicates if f == "min_score"), 0)
    high = next((v for f, v in predicates if f == "max_score"), 20000)
    if low > high:
        raise LexError("RANGE")
    return [t for t in registry.ordered() if _matches(t, predicates)]


def leaderboard(registry, args):
    """Return (top records, requested K) ordered by score then identifier."""
    check_args(args, {"n", "status", "category"}, ("n",))
    limit = parse_int(args["n"], 1, 100)
    predicates = []
    if "status" in args:
        predicates.append(("status", parse_status(args["status"])))
    if "category" in args:
        predicates.append(("category", parse_word(args["category"]).upper()))
    candidates = [t for t in registry.ordered() if _matches(t, predicates)]
    candidates.sort(key=lambda t: (-t.score, t.ident))
    return candidates[:limit], limit
