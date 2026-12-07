"""Integer statistical rollups and canonical protocol output formatters."""

from domain import coverage_bp


def format_source(source):
    """Render one inventory line without floating-point values."""
    return (
        f"SRC id={source.ident} title={source.title} category={source.category} "
        f"pages={source.pages} quality={source.quality} highlights={len(source.spans)} "
        f"coverage_bp={coverage_bp(source.spans, source.pages)}"
    )


def median_pages(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def p90_pages(values):
    """Nearest-rank 90th percentile using only non-negative integers."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (9 * len(ordered) + 9) // 10
    return ordered[max(0, rank - 1)]


def report_lines(records, version):
    """Build the fixed-shape library report; empty libraries use zeroes."""
    lines = [f"OK report version={version}"]
    count = len(records)
    pages = [source.pages for source in records]
    total_pages = sum(pages)
    total_quality = sum(source.quality for source in records)
    mean_pages_bp = total_pages * 1000 // count if count else 0
    mean_quality_bp = total_quality * 1000 // count if count else 0
    coverage_mean = sum(coverage_bp(source.spans, source.pages) for source in records)
    mean_coverage_bp = coverage_mean // count if count else 0
    categories = {}
    for source in records:
        key = source.category.lower()
        categories[key] = categories.get(key, 0) + 1
    top_category = "-"
    if categories:
        top_category = sorted(categories.items(), key=lambda item: (-item[1], item[0]))[0][0]
    largest = "-"
    if records:
        winner = sorted(records, key=lambda source: (-source.pages, source.ident.lower()))[0]
        largest = winner.ident
    lines.extend([
        f"records={count}",
        f"pages_total={total_pages}",
        f"pages_mean_bp={mean_pages_bp}",
        f"pages_median={median_pages(pages)}",
        f"pages_p90={p90_pages(pages)}",
        f"quality_mean_bp={mean_quality_bp}",
        f"coverage_mean_bp={mean_coverage_bp}",
        f"top_category={top_category}",
        f"largest={largest}",
    ])
    return lines
