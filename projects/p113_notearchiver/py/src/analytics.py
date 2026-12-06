"""Integer-only aggregate statistics for notebooks."""

from query import count_active, count_archived
from store import notes_in_notebook


def compute_stats(state, notebook):
    """Aggregate counts, floor mean, maximum, and distinct tag count."""
    total = 0
    score_sum = 0
    max_score = 0
    unique_tags = []
    for note in notes_in_notebook(state, notebook):
        total += 1
        score_sum += note["score"]
        if note["score"] > max_score:
            max_score = note["score"]
        for tag in note["tags"]:
            if tag not in unique_tags:
                unique_tags.append(tag)
    archived = count_archived(state, notebook)
    active = count_active(state, notebook)
    average = score_sum // total if total > 0 else 0
    return {
        "total": total,
        "archived": archived,
        "active": active,
        "avg": average,
        "max": max_score,
        "tags": len(unique_tags),
    }


def format_stats(stats):
    """Render statistics in the fixed protocol order."""
    return (
        f"OK total={stats['total']} arch={stats['archived']} "
        f"active={stats['active']} avg={stats['avg']} max={stats['max']} "
        f"tags={stats['tags']}"
    )
