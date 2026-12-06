"""Aggregate statistics over every collection's best key analysis."""

from query import collect, distinct_count
from ranking import analyze


def statistics(store):
    """Compute count, note total and integer key-confidence summaries."""
    sessions = collect(store)
    count = len(sessions)
    total_notes = 0
    total_distinct = 0
    confidences = []
    major_count = 0
    minor_count = 0
    for session in sessions:
        total_notes += len(session.notes)
        total_distinct += distinct_count(session.notes)
        result = analyze(session.notes)
        confidences.append(result["confidence"])
        if result["mode"] == "major":
            major_count += 1
        else:
            minor_count += 1
    if count == 0:
        return {
            "count": 0,
            "notes": 0,
            "distinct": 0,
            "average": 0,
            "median": 0,
            "minimum": 0,
            "maximum": 0,
            "major": 0,
            "minor": 0,
        }
    confidences.sort()
    total_confidence = sum(confidences)
    average = total_confidence // count
    midpoint = count // 2
    if count % 2 == 1:
        median = confidences[midpoint]
    else:
        median = (confidences[midpoint - 1] + confidences[midpoint]) // 2
    return {
        "count": count,
        "notes": total_notes,
        "distinct": total_distinct,
        "average": average,
        "median": median,
        "minimum": confidences[0],
        "maximum": confidences[-1],
        "major": major_count,
        "minor": minor_count,
    }


def stats_line(stats):
    """Format statistics for the line protocol."""
    return "STATS %d %d %d %d %d %d %d %d" % (
        stats["count"],
        stats["notes"],
        stats["average"],
        stats["median"],
        stats["minimum"],
        stats["maximum"],
        stats["major"],
        stats["minor"],
    )
