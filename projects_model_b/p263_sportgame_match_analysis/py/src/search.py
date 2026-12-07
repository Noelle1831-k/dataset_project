"""Predicate filtering, multi-key ordering and top-K style limits."""

from functools import cmp_to_key

import domain
import lexer

FILTER_KEYS = ("sport", "status", "min_goals", "max_goals", "min_score",
               "max_score", "sort", "order", "limit")
SORT_FIELDS = ("score", "goals", "assists", "minutes", "id", "sport")
TEXT_SORTS = ("id", "sport")


def parse_query(pairs):
    """Validate FILTER arguments into a normalised query dict."""
    bad = lexer.reject_unknown_keys(pairs, FILTER_KEYS)
    if bad:
        return None, bad
    query = {"status": "all", "sort": "score", "order": "desc", "limit": 20}
    status = pairs.get("status", "all").lower()
    if status not in ("all", domain.STATUS_PENDING, domain.STATUS_RECORDED):
        return None, "BAD_ARG"
    query["status"] = status
    if "sport" in pairs:
        sport = lexer.normalize_word(pairs["sport"])
        if not lexer.valid_word(sport):
            return None, "BAD_ARG"
        query["sport"] = sport
    sort = pairs.get("sort", "score").lower()
    if sort not in SORT_FIELDS:
        return None, "BAD_ARG"
    query["sort"] = sort
    order = pairs.get("order", "desc").lower()
    if order not in ("asc", "desc"):
        return None, "BAD_ARG"
    query["order"] = order
    for key in ("min_goals", "max_goals", "min_score", "max_score", "limit"):
        if key not in pairs:
            continue
        val = lexer.parse_int(pairs[key])
        if val is None:
            return None, "BAD_INT"
        if val < 0 or val > (100 if key == "limit" else 99999):
            return None, "RANGE"
        query[key] = val
    if query.get("min_goals", 0) > query.get("max_goals", 99999):
        return None, "RANGE"
    if query.get("min_score", 0) > query.get("max_score", 99999):
        return None, "RANGE"
    return query, None


def matches_query(match, query):
    """Evaluate the state, sport and recorded-metric predicates."""
    if query["status"] != "all" and match["status"] != query["status"]:
        return False
    if "sport" in query and match["sport"] != query["sport"]:
        return False
    if not domain.is_recorded(match):
        return False if any(k in query for k in ("min_goals", "max_goals", "min_score", "max_score")) else True
    goals = match["goals"]
    score = domain.performance_score(match)
    if "min_goals" in query and goals < query["min_goals"]:
        return False
    if "max_goals" in query and goals > query["max_goals"]:
        return False
    if "min_score" in query and score < query["min_score"]:
        return False
    if "max_score" in query and score > query["max_score"]:
        return False
    return True


def _primary(match, field):
    """Numeric or textual sort value; pending metrics collapse to -1."""
    if field in TEXT_SORTS:
        return match[field]
    if field == "score":
        return domain.performance_score(match) if domain.is_recorded(match) else -1
    return domain.field_value(match, field)


def compare_matches(left, right, field, order):
    """Primary field, then score descending, then id ascending."""
    a = _primary(left, field)
    b = _primary(right, field)
    if a != b:
        if order == "asc":
            return -1 if a < b else 1
        return -1 if a > b else 1
    sa = domain.performance_score(left)
    sb = domain.performance_score(right)
    if sa != sb:
        return -1 if sa > sb else 1
    if left["id"] != right["id"]:
        return -1 if left["id"] < right["id"] else 1
    return 0


def select(reg, query):
    """Filter, order and limit the repository contents."""
    rows = [m for m in reg.all_matches() if matches_query(m, query)]
    rows.sort(key=cmp_to_key(
        lambda a, b: compare_matches(a, b, query["sort"], query["order"])))
    if query["limit"] > 0:
        rows = rows[:query["limit"]]
    return rows


def render_row(match):
    """One canonical MATCH output row."""
    return "MATCH %s sport=%s status=%s goals=%s assists=%s minutes=%s score=%s" % (
        match["id"], match["sport"], match["status"],
        domain.render_metric(match, "goals"), domain.render_metric(match, "assists"),
        domain.render_metric(match, "minutes"), domain.render_score(match))


def run_filter(reg, _jrn, pairs):
    """FILTER command: header plus zero or more MATCH rows."""
    query, err = parse_query(pairs)
    if err:
        return False, ["ERR " + err]
    rows = select(reg, query)
    lines = ["OK FILTER count=%d" % len(rows)]
    for match in rows:
        lines.append(render_row(match))
    return True, lines
