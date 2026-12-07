"""Predicate filtering, multi-key sorting and top-K projection."""

from domain import STATUSES, Project
from lexer import parse_int, parse_word, require_keys

SORT_KEYS = ("id", "budget", "progress", "due", "risk")
MAX_LIMIT = 1000


def match_project(project, status, owner, min_budget, max_progress):
    """Inclusive predicate chain with short-circuit guards."""
    if status is not None and project.status != status:
        return False
    if owner is not None and project.owner != owner:
        return False
    if min_budget is not None and project.budget < min_budget:
        return False
    if max_progress is not None and project.progress > max_progress:
        return False
    return True


def sort_projects(projects, sort_key, descending):
    """Stable sort: primary key by order, ties always id ascending."""
    ordered = sorted(projects, key=lambda item: item.pid)
    if sort_key == "budget":
        ordered.sort(key=lambda item: item.budget, reverse=descending)
    elif sort_key == "progress":
        ordered.sort(key=lambda item: item.progress, reverse=descending)
    elif sort_key == "due":
        ordered.sort(key=lambda item: item.due, reverse=descending)
    elif sort_key == "risk":
        ordered.sort(key=lambda item: item.risk(), reverse=descending)
    elif descending:
        ordered.sort(key=lambda item: item.pid, reverse=True)
    return ordered


def apply_filter(registry, args):
    """Build the projection lines for FILTER arguments."""
    err = require_keys(args, (), ("status", "owner", "min_budget",
                                 "max_progress", "sort", "order", "limit"))
    if err:
        return err, []
    status = None
    if "status" in args:
        status = args["status"]
        if status not in STATUSES:
            return "BAD_STATUS", []
    owner = None
    if "owner" in args:
        owner = parse_word(args["owner"], 32)
        if owner is None:
            return "BAD_OWNER", []
    min_budget = None
    if "min_budget" in args:
        min_budget = parse_int(args["min_budget"], 0, 100000000)
        if min_budget is None:
            return "BAD_BUDGET", []
    max_progress = None
    if "max_progress" in args:
        max_progress = parse_int(args["max_progress"], 0, 100)
        if max_progress is None:
            return "BAD_PROGRESS", []
    sort_key = args.get("sort", "id")
    if sort_key not in SORT_KEYS:
        return "BAD_SORT", []
    order = args.get("order", "asc")
    if order not in ("asc", "desc"):
        return "BAD_ORDER", []
    limit = MAX_LIMIT
    if "limit" in args:
        limit = parse_int(args["limit"], 0, MAX_LIMIT)
        if limit is None:
            return "BAD_LIMIT", []
    selected = []
    for project in registry.all_projects():
        if match_project(project, status, owner, min_budget, max_progress):
            selected.append(project)
    selected = sort_projects(selected, sort_key, order == "desc")[:limit]
    lines = ["COUNT n=%d" % len(selected)]
    for project in selected:
        lines.append(project.to_line())
    return None, lines
