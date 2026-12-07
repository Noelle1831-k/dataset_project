"""Integer-only statistical rollups and report rendering."""

from search import top_notes


def median_score(ordered):
    """Compute the integer median of ascending scores."""
    count = len(ordered)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile90(ordered):
    """Return the nearest-rank p90 value from ascending scores."""
    if not ordered:
        return 0
    index = ((len(ordered) - 1) * 90) // 100
    return ordered[index]


def summarize(notes):
    """Build count, floored mean, median, and p90 metrics."""
    scores = sorted(note.score for note in notes)
    count = len(scores)
    total = sum(scores)
    average = total // count if count else 0
    return {
        "count": count,
        "avg": average,
        "median": median_score(scores),
        "p90": percentile90(scores),
    }


def render_report(notes, limit):
    """Render the summary and ranked top-note lines."""
    summary = summarize(notes)
    lines = [
        f"STATS count={summary['count']} avg={summary['avg']} "
        f"median={summary['median']} p90={summary['p90']}"
    ]
    for note in top_notes(notes, limit):
        lines.append(f"TOP {note.note_id} {note.score} {note.tag}")
    return lines
