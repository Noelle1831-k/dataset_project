"""Statistical rollups and canonical output formatting."""
from domain import attainment_bps, is_over_target
from search import top_rows


def summarize(sources):
    """Compute integer-only report metrics for an arbitrary source set."""
    values = sorted(item.revenue for item in sources)
    count = len(values)
    total = sum(values)
    target = sum(item.target for item in sources)
    mean = total // count if count else 0
    median = 0
    if count:
        median = values[count // 2] if count % 2 else (values[count // 2 - 1] + values[count // 2]) // 2
    p90 = values[max(0, (9 * count + 9) // 10 - 1)] if count else 0
    outliers = sum(1 for value in values if value > mean * 2)
    on_target = sum(1 for item in sources if is_over_target(item))
    below = count - on_target
    bps = total * 10000 // target if target > 0 else 0
    return (count, total, target, bps, mean, median, p90, outliers, on_target, below)


def render_filter(rows):
    """Render filtered rows in ranked order with a final count."""
    lines = [f"SRC {item.source_id} {item.category} {item.revenue} {item.target} {attainment_bps(item)}"
             for item in rows]
    lines.append(f"COUNT={len(rows)}")
    return lines


def render_report(sources):
    """Format the complete deterministic finance report."""
    count, total, target, bps, mean, median, p90, outliers, on_target, below = summarize(sources)
    leaders = top_rows(sources, 1)
    top = f"{leaders[0].source_id}:{leaders[0].revenue}" if leaders else "-"
    return [
        f"SOURCES={count}",
        f"TOTAL={total}",
        f"TARGET={target}",
        f"ATTAIN_BPS={bps}",
        f"MEAN={mean}",
        f"MEDIAN={median}",
        f"P90={p90}",
        f"OUTLIERS={outliers}",
        f"ON_TARGET={on_target}",
        f"BELOW_TARGET={below}",
        f"TOP={top}",
    ]
