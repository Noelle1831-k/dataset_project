"""Predicate filtering, stable multi-key sorting, and ranking."""

from lexer import ParseIssue, decode_int, require_keys

FILTER_KEYS = {
    "id", "priority", "category", "min_effort", "max_effort",
    "min_deadline", "max_deadline", "sort", "order", "limit",
}
SORT_FIELDS = {"score", "id", "priority", "effort", "deadline"}


def _matches(task, args):
    """Evaluate the conjunctive filter predicate."""
    if "id" in args and task.task_id != args["id"]:
        return False
    if "priority" in args and task.priority != decode_int(args, "priority"):
        return False
    if "category" in args and task.category != args["category"]:
        return False
    if "min_effort" in args and task.effort < decode_int(args, "min_effort"):
        return False
    if "max_effort" in args and task.effort > decode_int(args, "max_effort"):
        return False
    if "min_deadline" in args and task.deadline < decode_int(args, "min_deadline"):
        return False
    if "max_deadline" in args and task.deadline > decode_int(args, "max_deadline"):
        return False
    return True


def filter_tasks(tasks, args):
    """Filter, stably sort, and truncate a task collection."""
    require_keys(args, FILTER_KEYS, set())
    sort_key = args.get("sort", "id")
    order = args.get("order", "asc")
    if sort_key not in SORT_FIELDS:
        raise ParseIssue("DOMAIN")
    if order not in ("asc", "desc"):
        raise ParseIssue("DOMAIN")
    limit = 100
    if "limit" in args:
        limit = decode_int(args, "limit")
        if limit < 1 or limit > 100:
            raise ParseIssue("DOMAIN")
    selected = [task for task in tasks if _matches(task, args)]
    selected.sort(key=lambda task: task.task_id)
    key_fn = {
        "score": lambda task: task.score,
        "id": lambda task: task.task_id,
        "priority": lambda task: task.priority,
        "effort": lambda task: task.effort,
        "deadline": lambda task: task.deadline,
    }[sort_key]
    selected.sort(key=key_fn, reverse=(order == "desc"))
    return selected[:limit]


def leaderboard(tasks, k):
    """Return the highest-scoring tasks with an id tie-break."""
    ranked = sorted(tasks, key=lambda task: task.task_id)
    ranked.sort(key=lambda task: task.score, reverse=True)
    return ranked[:k]
