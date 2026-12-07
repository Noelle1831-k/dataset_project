"""Exact integer statistical rollups and canonical output formatters."""

from domain import tag_list


def format_snippet(snippet):
    """Render one canonical SNIP row."""
    tags = snippet.tags if snippet.tags else "-"
    return (
        f"SNIP id={snippet.ident} lang={snippet.lang} quality={snippet.quality} "
        f"lines={snippet.lines} title={snippet.title} tags={tags}"
    )


def format_rank(position, snippet):
    """Render one leaderboard row without tag noise."""
    return (
        f"RANK pos={position} id={snippet.ident} quality={snippet.quality} "
        f"lines={snippet.lines} title={snippet.title}"
    )


def compute_stats(items):
    """Compute floor-mean, lower-median, nearest-rank p90, and quality bands."""
    qualities = sorted(item.quality for item in items)
    count = len(qualities)
    if count == 0:
        return {"total": 0, "langs": 0, "tags": 0, "avg": 0, "median": 0,
                "p90": 0, "low": 0, "high": 0}
    total = 0
    low = 0
    high = 0
    for quality in qualities:
        total += quality
        if quality < 40:
            low += 1
        if quality >= 75:
            high += 1
    middle = count // 2
    if count % 2:
        median = qualities[middle]
    else:
        median = (qualities[middle - 1] + qualities[middle]) // 2
    rank = (90 * count + 99) // 100
    p90 = qualities[rank - 1]
    langs = {item.lang for item in items}
    tags = set()
    for item in items:
        tags.update(tag_list(item))
    return {"total": count, "langs": len(langs), "tags": len(tags),
            "avg": total // count, "median": median, "p90": p90,
            "low": low, "high": high}


def report_summary(items, lang=None):
    """Render the REPORT aggregate row, optionally restricted to one language."""
    stats = compute_stats(items)
    suffix = f" lang={lang}" if lang is not None else ""
    return (
        f"REPORT total={stats['total']} langs={stats['langs']} tags={stats['tags']} "
        f"avg_q={stats['avg']} median_q={stats['median']} p90_q={stats['p90']} "
        f"low={stats['low']} high={stats['high']}{suffix}"
    )
