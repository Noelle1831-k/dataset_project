"""Statistical rollups and canonical output rendering."""
from search import largest_entry, top_entries


def median_size(sizes):
    """Return a non-negative integer median using floor averaging."""
    ordered = sorted(sizes)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summarize(entries):
    """Calculate report fields for zero or more entries."""
    count = len(entries)
    total = sum(entry.size for entry in entries)
    if count == 0:
        return {"entries": 0, "total": 0, "mean": 0, "median": 0, "largest": "-"}
    biggest = largest_entry(entries)
    return {
        "entries": count,
        "total": total,
        "mean": total // count,
        "median": median_size([entry.size for entry in entries]),
        "largest": biggest.path if biggest is not None else "-",
    }


def render_report(summary) -> str:
    """Format a compact single-line report."""
    return ("OK REPORT entries=%d total=%d mean=%d median=%d largest=%s" %
            (summary["entries"], summary["total"], summary["mean"],
             summary["median"], summary["largest"]))


def render_items(title: str, entries):
    """Format a listing header followed by canonical item rows."""
    lines = ["OK %s count=%d" % (title, len(entries))]
    for entry in entries:
        lines.append("ITEM path=%s size=%d kind=%s" % (entry.path, entry.size, entry.kind))
    return "\n".join(lines)
