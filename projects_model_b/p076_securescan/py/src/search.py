"""Predicate filtering, range scans, sorting and top-K selection."""
from domain import CATEGORY_WEIGHTS, threat_index, severity, valid_status
from lexer import parse_int, split_predicate


def _compare(actual, op, expected):
    if op == "=":
        return actual == expected
    if op == ">":
        return actual > expected
    if op == ">=":
        return actual >= expected
    if op == "<":
        return actual < expected
    return actual <= expected


def _build_predicate(token):
    """Validate one FILTER term into (field, op, value) or an error code."""
    parts = split_predicate(token)
    if parts is None:
        return "BAD_ARG", None
    field, op, raw = parts
    if field == "risk":
        value = parse_int(raw, 0, 1000)
        if value is None:
            return "BAD_RISK", None
        return None, ("risk", op, value)
    if field == "category":
        if op != "=":
            return "BAD_OP", None
        if raw not in CATEGORY_WEIGHTS:
            return "BAD_CATEGORY", None
        return None, ("category", op, raw)
    if field == "status":
        if op != "=":
            return "BAD_OP", None
        if not valid_status(raw):
            return "BAD_STATUS", None
        return None, ("status", op, raw)
    return "BAD_FIELD", None


def _matches(entity, predicate):
    if predicate is None:
        return True
    field, op, value = predicate
    if field == "risk":
        return _compare(entity.risk, op, value)
    if field == "category":
        return entity.category == value
    return entity.status == value


def _sort_by_risk(items):
    """Insertion sort: risk descending, id ascending for exact ties."""
    for pos in range(1, len(items)):
        current = items[pos]
        scan = pos - 1
        while scan >= 0 and (items[scan].risk < current.risk or
                             (items[scan].risk == current.risk and
                              items[scan].scan_id > current.scan_id)):
            items[scan + 1] = items[scan]
            scan -= 1
        items[scan + 1] = current
    return items


def handle_filter(registry, tokens):
    if len(tokens) > 2:
        return "SYNTAX", []
    predicate = None
    if len(tokens) == 2:
        err, predicate = _build_predicate(tokens[1])
        if err is not None:
            return err, []
    items = [e for e in registry.all_entities() if _matches(e, predicate)]
    _sort_by_risk(items)
    lines = []
    for entity in items:
        lines.append("REC %s %s %d %s %d %s" % (
            entity.scan_id, entity.target, entity.risk, entity.status,
            threat_index(entity.risk, entity.category), severity(entity.risk)))
    lines.append("TOTAL %d" % len(items))
    return None, lines


def handle_leaderboard(registry, tokens):
    if len(tokens) > 2:
        return "SYNTAX", []
    limit = 10 if len(tokens) == 1 else parse_int(tokens[1], 1, 50)
    if limit is None:
        return "BAD_K", []
    ranked = [(threat_index(e.risk, e.category), e.risk, e.scan_id, e)
              for e in registry.all_entities()]
    ranked.sort(key=lambda row: (-row[0], -row[1], row[2]))
    shown = ranked[:limit]
    lines = ["LEADERBOARD n=%d" % len(shown)]
    for pos, (threat, risk, scan_id, entity) in enumerate(shown, 1):
        lines.append("RANK %d %s %d %s" % (
            pos, scan_id, threat, severity(entity.risk)))
    return None, lines
