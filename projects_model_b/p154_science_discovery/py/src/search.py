"""Predicate filtering, deterministic sorting, and bounded result sets."""
from domain import STATUS_LABELS, STATUS_REMOVED, status_name, valid_field
from lexer import parse_int

SORT_MODES = ("score", "id")


def build_query(pairs):
    """Validate FILTER key/value pairs into a normalized query mapping."""
    query = {"field": None, "status": None, "min": 0, "sort": "score", "limit": 10}
    if "field" in pairs:
        if not valid_field(pairs["field"]):
            return "FIELD", None
        query["field"] = pairs["field"]
    if "status" in pairs:
        state = pairs["status"]
        if state not in STATUS_LABELS:
            return "STATUS", None
        query["status"] = state
    if "min" in pairs:
        value = parse_int(pairs["min"], 0, 1000000000)
        if value is None:
            return "RANGE", None
        query["min"] = value
    if "sort" in pairs:
        if pairs["sort"] not in SORT_MODES:
            return "ARGS", None
        query["sort"] = pairs["sort"]
    if "limit" in pairs:
        value = parse_int(pairs["limit"], 1, 50)
        if value is None:
            return "RANGE", None
        query["limit"] = value
    return None, query


def sort_rows(rows, mode):
    """Sort by descending score then id, or by id alone."""
    if mode == "id":
        return sorted(rows, key=lambda item: item.ident)
    return sorted(rows, key=lambda item: (-item.score, item.ident))


def filter_experiments(registry, query):
    """Return (total matches, displayed rows) for a normalized query."""
    candidates = []
    for experiment in registry.all():
        if query["status"] is None:
            if experiment.status == STATUS_REMOVED:
                continue
        elif status_name(experiment.status) != query["status"]:
            continue
        if query["field"] is not None and experiment.field != query["field"]:
            continue
        if experiment.score < query["min"]:
            continue
        candidates.append(experiment)
    ordered = sort_rows(candidates, query["sort"])
    return len(ordered), ordered[:query["limit"]]


def render_filter(total, rows):
    """Render COUNT plus canonical EXP records."""
    lines = ["COUNT %d" % total]
    for experiment in rows:
        lines.append("EXP %s %s %d %s %d %d %d %d" % (
            experiment.ident, experiment.field, experiment.tier,
            status_name(experiment.status), experiment.score,
            experiment.samples, experiment.runs, experiment.revision))
    return lines
