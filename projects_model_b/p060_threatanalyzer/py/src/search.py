"""Predicate filtering, deterministic multi-key sorting and leaderboards."""
from lexer import LexError, comparison, parse_int

NUMERIC = {"severity": (1, 10), "confidence": (0, 100)}
TEXT = {"status": ("open", "triage", "closed"), "source": ("net", "log", "user", "host"),
        "category": ("malware", "phish", "intrusion", "anomaly", "exfil")}
SORT_KEYS = {"id", "risk", "severity", "confidence"}

def compare(left, op, right):
    if op == "=":
        return left == right
    if op == ">=":
        return left >= right
    if op == "<=":
        return left <= right
    if op == ">":
        return left > right
    return left < right

def parse_filter(tokens):
    predicates, options = [], {"sort": "id", "order": "asc", "limit": None}
    for token in tokens:
        key, op, value = comparison(token)
        if key in options:
            if op != "=":
                raise LexError("syntax")
            if key == "limit":
                options[key] = parse_int(value, 1, 1000)
            elif key == "order" and value in ("asc", "desc"):
                options[key] = value
            elif key == "sort" and value in SORT_KEYS:
                options[key] = value
            else:
                raise LexError("value")
            continue
        if key in NUMERIC:
            predicates.append((key, op, parse_int(value, *NUMERIC[key])))
        elif key in TEXT and op == "=" and value in TEXT[key]:
            predicates.append((key, op, value))
        else:
            raise LexError("syntax")
    return predicates, options

def matches(threat, predicates):
    for key, op, value in predicates:
        if not compare(getattr(threat, key), op, value):
            return False
    return True

def rank_key(threat, key):
    if key == "id":
        return threat.id
    if key == "risk":
        return threat.risk()
    return getattr(threat, key)

def filter_rows(registry, tokens):
    predicates, options = parse_filter(tokens)
    rows = [threat for threat in registry.all() if matches(threat, predicates)]
    rows.sort(key=lambda threat: threat.id)
    if options["sort"] == "id":
        rows.sort(key=lambda threat: threat.id, reverse=options["order"] == "desc")
    else:
        rows.sort(key=lambda threat: rank_key(threat, options["sort"]),
                  reverse=options["order"] == "desc")
    if options["limit"] is not None:
        rows = rows[:options["limit"]]
    return rows

def leaderboard(registry, fields):
    if set(fields) == {"metric", "top"}:
        metric, top = fields["metric"], parse_int(fields["top"], 1, 100)
    elif set(fields) == {"metric"}:
        metric, top = fields["metric"], 5
    elif set(fields) == {"top"}:
        metric, top = "risk", parse_int(fields["top"], 1, 100)
    else:
        raise LexError("arg")
    if metric not in {"risk", "severity", "confidence"}:
        raise LexError("value")
    rows = registry.all()
    rows.sort(key=lambda threat: threat.id)
    rows.sort(key=lambda threat: rank_key(threat, metric), reverse=True)
    return rows[:top], metric
