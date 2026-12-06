"""Roster-wide integer aggregates and the STATS report."""

from store import quest_grade, quest_score


def grade_counts(roster):
    counts = {"S": 0, "A": 0, "B": 0, "C": 0, "D": 0}
    for quest in roster.snapshot():
        counts[quest_grade(quest_score(quest))] += 1
    return counts


def stats_line(roster):
    """Format count, total, floor mean, extrema, and grade buckets."""
    items = roster.snapshot()
    count = len(items)
    if count == 0:
        return "STATS count=0 total=0 avg=0 min=0 max=0 S=0 A=0 B=0 C=0 D=0"
    total = 0
    low = 10 ** 9
    high = -1
    for quest in items:
        score = quest_score(quest)
        total += score
        if score < low:
            low = score
        if score > high:
            high = score
    average = total // count
    counts = grade_counts(roster)
    return ("STATS count=%d total=%d avg=%d min=%d max=%d "
            "S=%d A=%d B=%d C=%d D=%d") % (
                count, total, average, low, high,
                counts["S"], counts["A"], counts["B"],
                counts["C"], counts["D"])
