"""Integer statistics and canonical report/filter output formatting."""

import domain
import search


def compute_stats(records, groups):
    """Calculate floor-safe rollups with no floating-point arithmetic."""
    count = len(records)
    sizes = sorted(record.size for record in records)
    total = sum(sizes)
    mean = total // count if count else 0
    if count == 0:
        median = 0
        p90 = 0
    elif count % 2 == 1:
        median = sizes[count // 2]
        p90 = sizes[((count - 1) * 90) // 100]
    else:
        median = (sizes[count // 2 - 1] + sizes[count // 2]) // 2
        p90 = sizes[((count - 1) * 90) // 100]
    outliers = 0
    for value in sizes:
        if value > mean * 2:
            outliers += 1
    duplicates, reclaim = search.totals(groups)
    rate = (duplicates * 10000) // count if count else 0
    return {
        "files": count, "groups": len(groups), "duplicates": duplicates,
        "reclaim": reclaim, "mean": mean, "median": median, "p90": p90,
        "outliers": outliers, "rate": rate,
    }


def render_groups(records, top):
    """Render the duplicate-group report in canonical order."""
    groups = search.build_groups(records)
    duplicates, reclaim = search.totals(groups)
    lines = ["REPORT groups=%d duplicates=%d reclaim=%d" % (len(groups), duplicates, reclaim)]
    for group in search.top_groups(groups, top):
        lines.append("GROUP size=%d hash=%s count=%d reclaim=%d keep=%s" % (
            group["size"], group["hash"], group["count"], group["reclaim"], group["keep"]))
        for record in group["files"]:
            lines.append(record.line())
    return lines


def render_stats(records):
    """Render the integer statistics report."""
    groups = search.build_groups(records)
    values = compute_stats(records, groups)
    return ["STATS files=%d groups=%d duplicates=%d reclaim=%d mean_size=%d median_size=%d p90_size=%d outliers=%d dup_rate_bp=%d" % (
        values["files"], values["groups"], values["duplicates"], values["reclaim"],
        values["mean"], values["median"], values["p90"], values["outliers"], values["rate"])]


def prepare_report(fields):
    """Validate REPORT mode and display limit."""
    import lexer
    lexer.require_only(fields, {"mode", "top"})
    mode = fields.get("mode", "groups")
    if mode not in ("groups", "stats"):
        raise lexer.TokenError(domain.ST_BAD_ARG)
    top = lexer.parse_uint(fields["top"], 1, domain.MAX_TOP) if "top" in fields else domain.DEFAULT_TOP
    return mode, top


def render_filter(matches, limit):
    """Render matched rows with a bounded viewport."""
    shown = matches[:limit]
    lines = ["FILTER matched=%d shown=%d" % (len(matches), len(shown))]
    for record in shown:
        lines.append(record.line(True))
    return lines
