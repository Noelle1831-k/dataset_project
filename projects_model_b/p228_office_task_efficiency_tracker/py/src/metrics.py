"""Statistical rollups, percentile helpers and output formatters."""
from domain import CATEGORIES, STATUS_DONE, STATUS_OPEN, category_of
from lexer import ParseError, reject_unknown
from ops import Outcome


def format_task(task):
    """Canonical single-line rendering of a task, fields in fixed order."""
    return ("TASK id=%s cat=%s status=%s est=%d spent=%d due=%d done_at=%d"
            " score=%d" % (task.tid, task.cat, task.status, task.est,
                           task.spent, task.due, task.done_at, task.score()))


def mean_of(values):
    """Floored integer arithmetic mean of a non-empty list."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(sorted_values):
    """Floored median of an ascending list."""
    size = len(sorted_values)
    mid = size // 2
    if size % 2 == 1:
        return sorted_values[mid]
    return (sorted_values[mid - 1] + sorted_values[mid]) // 2


def percentile_of(sorted_values, percent):
    """Nearest-rank coefficient percentile with a floored index."""
    index = ((len(sorted_values) - 1) * percent) // 100
    return sorted_values[index]


def utilization_bps(planned, spent):
    """Planned minutes per actually spent minute, in basis points."""
    if spent <= 0:
        return 0
    return (planned * 10000) // spent


def run_report(registry, fields):
    """REPORT command entry point: global rollup then per-category rollups."""
    reject_unknown(fields, ("cat",))
    want_cat = None
    if "cat" in fields:
        want_cat = category_of(fields["cat"])
        if want_cat is None:
            raise ParseError("ARG")
    done = []
    for task in registry.all():
        if task.status != STATUS_DONE:
            continue
        if want_cat is not None and task.cat != want_cat:
            continue
        done.append(task)
    if len(done) == 0:
        return Outcome(False, ["ERR EMPTY"])
    scores = sorted(task.score() for task in done)
    total_est = 0
    total_spent = 0
    total_weighted = 0
    ontime = 0
    for task in done:
        total_est += task.est
        total_spent += task.spent
        total_weighted += task.weighted
        if task.done_at <= task.due:
            ontime += 1
    lines = ["REPORT n=%d mean=%d median=%d p90=%d best=%d worst=%d"
             " util=%d ontime=%d focus=%d"
             % (len(done), mean_of(scores), median_of(scores),
                percentile_of(scores, 90), scores[-1], scores[0],
                utilization_bps(total_est, total_spent), ontime,
                total_weighted // max(1, total_spent))]
    for name in CATEGORIES:
        if want_cat is not None and name != want_cat:
            continue
        rows = [task for task in done if task.cat == name]
        if len(rows) == 0:
            continue
        cat_scores = sorted(task.score() for task in rows)
        cat_est = sum(task.est for task in rows)
        cat_spent = sum(task.spent for task in rows)
        lines.append("CAT cat=%s n=%d mean=%d util=%d"
                     % (name, len(rows), mean_of(cat_scores),
                        utilization_bps(cat_est, cat_spent)))
    return Outcome(True, lines)
