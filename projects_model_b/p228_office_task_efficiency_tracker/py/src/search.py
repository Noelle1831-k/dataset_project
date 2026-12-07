"""Predicate filtering, multi-key ordering and top-K selection."""
from domain import CATEGORIES, STATUS_DONE, STATUS_OPEN, category_of
from lexer import (ParseError, is_valid_id, optional_int, reject_unknown,
                   require_int)
from metrics import format_task
from ops import Outcome

SORT_MODES = ("id", "eff", "spent", "due")
STATUS_MODES = ("open", "done", "all")
K_MAX = 4096


def _status_mode(fields):
    """Decode the optional status predicate."""
    raw = fields.get("status", "all").lower()
    if raw not in STATUS_MODES:
        raise ParseError("ARG")
    return raw


def _sort_mode(fields):
    """Decode the optional ordering mode."""
    raw = fields.get("sort", "id").lower()
    if raw not in SORT_MODES:
        raise ParseError("ARG")
    return raw


def _key_for(task, mode):
    """Build the deterministic multi-key tuple for one ordering mode."""
    if mode == "eff":
        return (-task.score(), task.spent, task.tid)
    if mode == "spent":
        return (-task.spent, task.tid)
    if mode == "due":
        return (task.due, task.tid)
    return (task.tid,)


def select_tasks(registry, fields):
    """Apply id/category/status predicates and return ordered tasks."""
    reject_unknown(fields, ("id", "cat", "status", "sort", "k"))
    want_id = fields.get("id")
    if want_id is not None and not is_valid_id(want_id):
        raise ParseError("ARG")
    want_cat = None
    if "cat" in fields:
        want_cat = category_of(fields["cat"])
        if want_cat is None:
            raise ParseError("ARG")
    mode = _sort_mode(fields)
    status = _status_mode(fields)
    limit = optional_int(fields, "k", 1, K_MAX, K_MAX)
    matched = []
    for task in registry.all():
        if want_id is not None and task.tid != want_id:
            continue
        if want_cat is not None and task.cat != want_cat:
            continue
        if status == STATUS_OPEN and task.status != STATUS_OPEN:
            continue
        if status == STATUS_DONE and task.status != STATUS_DONE:
            continue
        matched.append(task)
    matched.sort(key=lambda task: _key_for(task, mode))
    shown = matched[:limit]
    return matched, shown


def run_filter(registry, fields):
    """FILTER command entry point returning rendered TASK lines plus TOTAL."""
    matched, shown = select_tasks(registry, fields)
    lines = []
    for task in shown:
        lines.append(format_task(task))
    lines.append("TOTAL matched=%d shown=%d" % (len(matched), len(shown)))
    return Outcome(True, lines)


def scan_range(registry, low, high):
    """Count tasks whose planned minutes fall inside [low, high]."""
    count = 0
    for task in registry.all():
        if low <= task.est <= high:
            count += 1
    return count


def category_counts(registry):
    """Aggregate ordered per-category counters for reporting."""
    totals = {}
    for name in CATEGORIES:
        totals[name] = 0
    for task in registry.all():
        totals[task.cat] += 1
    return totals


def require_k(fields):
    """Strict top-K decoder used by report callers."""
    return require_int(fields, "k", 1, K_MAX)
