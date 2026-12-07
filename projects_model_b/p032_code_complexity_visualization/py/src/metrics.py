"""Statistical rollups and canonical output rendering."""
from domain import GRADES


GRADE_ORDER = ("LOW", "MEDIUM", "HIGH", "CRITICAL")


def snippet_line(snippet):
    """Canonical row shared by FILTER and other tabular output."""
    return (f"SNIPPET id={snippet.ident} lang={snippet.lang} loc={snippet.loc} "
            f"cyclo={snippet.cyclo} depth={snippet.depth} dup={snippet.dup} "
            f"risk={snippet.risk} grade={snippet.grade}")


def render_filter(items):
    lines = [f"FILTER count={len(items)}"]
    lines.extend(snippet_line(item) for item in items)
    return lines


def render_leaderboard(items, metric, top, order):
    lines = [f"LEADERBOARD metric={metric} top={top} order={order} "
             f"count={len(items)}"]
    for rank, item in enumerate(items, start=1):
        value = getattr(item, metric)
        lines.append(f"RANK rank={rank} id={item.ident} value={value} "
                     f"risk={item.risk} grade={item.grade}")
    return lines


def median(values):
    """Integer median: lower-middle for the even case is averaged exactly."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def p90(values):
    """Nearest-rank 90th percentile with integer arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (90 * len(ordered) + 99) // 100
    return ordered[max(0, rank - 1)]


def render_report(items):
    """Build the aggregate report and its highest-risk hotspot."""
    count = len(items)
    total_loc = sum(item.loc for item in items)
    total_cyclo = sum(item.cyclo for item in items)
    total_depth = sum(item.depth for item in items)
    total_dup = sum(item.dup for item in items)
    risks = [item.risk for item in items]
    average = sum(risks) // count if count else 0
    peak = max(risks) if risks else 0
    counts = {grade: 0 for grade in GRADES}
    for item in items:
        counts[item.grade] += 1
    summary = (f"REPORT count={count} loc_total={total_loc} "
               f"cyclo_total={total_cyclo} depth_total={total_depth} "
               f"dup_total={total_dup} risk_avg={average} "
               f"risk_median={median(risks)} risk_p90={p90(risks)} "
               f"max_risk={peak}")
    for grade in reversed(GRADE_ORDER):
        summary += f" {grade.lower()}={counts[grade]}"
    if not items:
        return [summary, "TOP id=none risk=0 grade=NONE"]
    hotspot = sorted(items, key=lambda item: (-item.risk, item.ident))[0]
    return [summary, f"TOP id={hotspot.ident} risk={hotspot.risk} "
                     f"grade={hotspot.grade}"]
