"""Predicate filtering, stable multi-key ordering and top-K leaderboards."""

from domain import PROGRESS_MAX, risk_score
from lexer import CliError, decode_enum, decode_int, decode_pairs

FILTER_KEYS = ("status", "min_progress", "max_spend", "sort", "desc", "top")
STATUSES = ("healthy", "watch", "critical", "done")
SORTS = ("id", "progress", "spend", "risk")


def parse_filter(tokens):
    """Decode optional filter clauses into a normalized specification."""
    if len(tokens) > 6:
        raise CliError("FILTER_ARG")
    pairs = decode_pairs(tokens, FILTER_KEYS)
    spec = {
        "status": None,
        "min_progress": 0,
        "max_spend": 1000000000000000,
        "sort": "id",
        "desc": False,
        "top": 200,
    }
    if "status" in pairs:
        spec["status"] = decode_enum(pairs["status"], STATUSES)
    if "min_progress" in pairs:
        spec["min_progress"] = decode_int(pairs["min_progress"], 0, PROGRESS_MAX)
    if "max_spend" in pairs:
        spec["max_spend"] = decode_int(pairs["max_spend"], 0, 1000000000000000)
    if "sort" in pairs:
        spec["sort"] = decode_enum(pairs["sort"], SORTS)
    if "desc" in pairs:
        spec["desc"] = decode_int(pairs["desc"], 0, 1) == 1
    if "top" in pairs:
        spec["top"] = decode_int(pairs["top"], 1, 200)
    return spec


def metric_value(project, metric):
    """Resolve a sortable primary metric."""
    if metric == "progress":
        return project.progress
    if metric == "spend":
        return project.spent
    if metric == "risk":
        return risk_score(project)
    return 0


def filter_projects(projects, spec):
    """Apply predicates, stable ordering, and a top-K slice."""
    selected = []
    for project in projects:
        if spec["status"] is not None:
            from domain import derive_status
            if derive_status(project) != spec["status"]:
                continue
        if project.progress < spec["min_progress"]:
            continue
        if project.spent > spec["max_spend"]:
            continue
        selected.append(project)
    selected.sort(key=lambda item: item.ident)
    if spec["sort"] == "id":
        selected.sort(key=lambda item: item.ident, reverse=spec["desc"])
    else:
        selected.sort(key=lambda item: metric_value(item, spec["sort"]),
                      reverse=spec["desc"])
    return selected[:spec["top"]]


def leaderboard(projects, metric, top):
    """Rank projects by a metric with ascending id tie-breaking."""
    ranked = sorted(projects, key=lambda item: item.ident)
    ranked.sort(key=lambda item: metric_value(item, metric), reverse=True)
    return ranked[:top]
