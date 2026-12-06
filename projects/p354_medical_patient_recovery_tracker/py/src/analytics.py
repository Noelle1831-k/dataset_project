"""Aggregate statistics and the fixed multi-line STATS report."""

from store import score_of, tier_of
from parser import valid_plan
from ranking import order


def total_of(records):
    total = 0
    for record in records:
        total += score_of(record)
    return total


def average_of(records):
    """Integer floor mean; callers must guard the empty case."""
    if not records:
        return 0
    total = total_of(records)
    return total // len(records)


def sorted_scores(records):
    scores = []
    for record in records:
        scores.append(score_of(record))
    scores.sort()
    return scores


def median_of(records):
    """Lower median keeps the value an element of the sample."""
    scores = sorted_scores(records)
    if not scores:
        return 0
    index = (len(scores) - 1) // 2
    return scores[index]


def extremes(records):
    scores = sorted_scores(records)
    if not scores:
        return (0, 0)
    return (scores[0], scores[len(scores) - 1])


def tier_counts(records):
    """Bucket counts in A/B/C/D order."""
    counts = {"A": 0, "B": 0, "C": 0, "D": 0}
    for record in records:
        letter = tier_of(score_of(record))
        counts[letter] += 1
    return counts


def best_of(records):
    """Highest score, ties resolved by ascending id."""
    if not records:
        return None
    ranked = order(records, "score", -1)
    return ranked[0]


def select_plan(store, plan):
    if plan == "*":
        return store.records()
    return store.filter_plan(plan)


def run_stats(store, args):
    """STATS [plan] emits the seven-line deterministic report."""
    if len(args) > 1:
        return "ERR ARGS"
    plan = "*"
    if len(args) == 1:
        plan = args[0]
        if plan != "*" and not valid_plan(plan):
            return "ERR PLAN"
    records = select_plan(store, plan)
    count = len(records)
    lines = []
    lines.append("COUNT " + str(count))
    if count == 0:
        lines.append("AVG_SCORE NONE")
        lines.append("MEDIAN_SCORE NONE")
        lines.append("MIN_SCORE NONE")
        lines.append("MAX_SCORE NONE")
        lines.append("TIERS A 0 B 0 C 0 D 0")
        lines.append("TOP NONE")
        return "\n".join(lines)
    avg = average_of(records)
    med = median_of(records)
    low, high = extremes(records)
    counts = tier_counts(records)
    lines.append("AVG_SCORE " + str(avg))
    lines.append("MEDIAN_SCORE " + str(med))
    lines.append("MIN_SCORE " + str(low))
    lines.append("MAX_SCORE " + str(high))
    tiers = "TIERS A " + str(counts["A"])
    tiers += " B " + str(counts["B"])
    tiers += " C " + str(counts["C"])
    tiers += " D " + str(counts["D"])
    lines.append(tiers)
    top = best_of(records)
    lines.append("TOP " + top["id"] + " " + str(score_of(top)))
    return "\n".join(lines)
