"""Predicate filtering, deterministic sorting and top-K ranking."""
from domain import PAUSED
from lexer import parse_direction, parse_sort, to_int


def build_query(options):
    """Translate report options into a validated query dictionary."""
    query = {"status": None, "min_minutes": None, "max_minutes": None,
             "sort": "id", "dir": "asc"}
    for key, value in options.items():
        if key == "status":
            if value not in ("active", PAUSED):
                return None
            query["status"] = value
        elif key in ("min_minutes", "max_minutes"):
            number = to_int(value, 0, 1000000000)
            if number is None:
                return None
            query[key] = number
        elif key == "sort":
            key_value = parse_sort(value)
            if key_value is None:
                return None
            query["sort"] = key_value
        elif key == "dir":
            direction = parse_direction(value)
            if direction is None:
                return None
            query["dir"] = direction
        else:
            return None
    return query


def matches(learner, query):
    """Apply inclusive status and minutes predicates."""
    if query["status"] is not None and learner.status != query["status"]:
        return False
    if query["min_minutes"] is not None and learner.minutes < query["min_minutes"]:
        return False
    if query["max_minutes"] is not None and learner.minutes > query["max_minutes"]:
        return False
    return True


def sort_value(learner, key):
    """Return the integer or textual sort projection for a learner."""
    if key == "minutes":
        return learner.minutes
    if key == "vocab":
        return learner.vocab
    if key == "grammar":
        return learner.grammar
    if key == "progress":
        return learner.progress_bps()
    return learner.learner_id


def sort_rows(rows, key, direction):
    """Sort by projection; keep ID ascending as the stable tie-break."""
    reverse = direction == "desc"
    if key == "id":
        return sorted(rows, key=lambda row: row.learner_id, reverse=reverse)
    ordered = sorted(rows, key=lambda row: row.learner_id)
    return sorted(ordered, key=lambda row: sort_value(row, key), reverse=reverse)


def select_rows(rows, query):
    """Filter, project and sort a learner collection."""
    chosen = [row for row in rows if matches(row, query)]
    return sort_rows(chosen, query["sort"], query["dir"])


def metric_value(learner, metric):
    """Resolve a leaderboard metric to its integer score."""
    if metric == "minutes":
        return learner.minutes
    if metric == "vocab":
        return learner.vocab
    if metric == "grammar":
        return learner.grammar
    return learner.mastery_bps()


def leaderboard(rows, metric, limit):
    """Return top rows by descending metric and ascending ID."""
    ranked = sorted(rows, key=lambda row: (-metric_value(row, metric), row.learner_id))
    return ranked[:limit]
