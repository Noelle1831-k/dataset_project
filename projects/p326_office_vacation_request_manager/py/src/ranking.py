"""Deterministic employee ranking over approved vacation days."""

from parser import parse_int, parse_filter, KINDS


class Score:
    """Aggregated ranking key for one employee."""

    def __init__(self, emp):
        self.emp = emp
        self.days = 0
        self.count = 0
        self.priority_sum = 0


def collect_scores(store, kind_filter):
    """Fold approved rows into per-employee ranking keys."""
    scores = []
    for ledger in store.employees:
        scores.append(Score(ledger.emp))
    for row in store.requests:
        if row.status != "APPROVED":
            continue
        if kind_filter is not None and row.kind != kind_filter:
            continue
        found = None
        for score in scores:
            if score.emp == row.emp:
                found = score
                break
        if found is None:
            found = Score(row.emp)
            scores.append(found)
        found.days += row.days
        found.count += 1
        found.priority_sum += row.priority
    return scores


def compare(left, right):
    """True when left must sort before right: days, count, priority, name."""
    if left.days != right.days:
        return left.days > right.days
    if left.count != right.count:
        return left.count > right.count
    if left.priority_sum != right.priority_sum:
        return left.priority_sum > right.priority_sum
    return left.emp < right.emp


def sort_scores(scores):
    """Insertion sort keeps the tie-break rules explicit and stable."""
    for pos in range(1, len(scores)):
        item = scores[pos]
        scan = pos - 1
        while scan >= 0 and compare(item, scores[scan]):
            scores[scan + 1] = scores[scan]
            scan -= 1
        scores[scan + 1] = item
    return scores


def cmd_top(store, tokens):
    """TOP n [kind] -> ranked prefix of employees holding approved days."""
    if len(tokens) < 2 or len(tokens) > 3:
        return ["ERR SYNTAX"]
    want = parse_int(tokens[1], 1, 100)
    if want is None:
        return ["ERR ARG"]
    kind_filter = None
    if len(tokens) == 3:
        kind_filter = parse_filter(tokens[2], KINDS)
        if kind_filter is False:
            return ["ERR ARG"]
    scores = collect_scores(store, kind_filter)
    active = []
    for score in scores:
        if score.count > 0:
            active.append(score)
    sort_scores(active)
    shown = want
    if shown > len(active):
        shown = len(active)
    lines = ["TOP %d" % shown]
    pos = 0
    while pos < shown:
        score = active[pos]
        lines.append("RANK %d %s %d %d" % (
            pos + 1, score.emp, score.days, score.count))
        pos += 1
    return lines
