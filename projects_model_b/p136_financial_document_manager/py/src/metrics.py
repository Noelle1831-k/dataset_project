"""Integer statistical rollups and canonical protocol formatters."""

from domain import EXPIRED, status_for
from search import top_categories


def compute_stats(values):
    """Calculate exact integer summary statistics for non-negative values."""
    values = sorted(values)
    count = len(values)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0, "p90": 0, "max": 0}
    total = sum(values)
    mean = total // count
    middle = count // 2
    if count % 2 == 1:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    index = ((count - 1) * 90) // 100
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "p90": values[index],
        "max": values[-1],
    }


def format_document(doc):
    return (f"DOC id={doc.doc_id} category={doc.category} amount={doc.amount} "
            f"retention={doc.retention} security={doc.security} version={doc.version}")


def format_row(doc):
    return (f"ROW id={doc.doc_id} category={doc.category} amount={doc.amount} "
            f"retention={doc.retention} security={doc.security} version={doc.version}")


def format_report(day, records, top_k):
    """Render status counts, ranked categories, and integer statistics."""
    active = 0
    due = 0
    expired = 0
    live_amounts = []
    for doc in records:
        state = status_for(doc, day)
        if state == EXPIRED:
            expired += 1
        else:
            live_amounts.append(doc.amount)
            if state == "DUE":
                due += 1
            else:
                active += 1
    lines = [f"REPORT day={day} total={len(records)} active={active} due={due} expired={expired}"]
    for rank, (name, count, amount) in enumerate(top_categories(records, day, top_k), 1):
        lines.append(f"CATEGORY rank={rank} name={name} count={count} amount={amount}")
    stats = compute_stats(live_amounts)
    lines.append("STAT count={count} total={total} mean={mean} median={median} p90={p90} max={max}".format(**stats))
    return lines
