"""Integer-only scoring and aggregate statistics formatting."""

from parser import MAX_COLOR
import ranking


def pending_count(store):
    total = 0
    for color in range(1, MAX_COLOR + 1):
        if store.anchor_count(color) == 2 and not store.has_link(color):
            total += 1
    return total


def link_component(store):
    total = 0
    for color in range(1, MAX_COLOR + 1):
        length = store.link_len(color)
        if length > 0:
            total += 100 + 10 * (length - 2)
    return total


def compute_score(store):
    comp = link_component(store)
    pending = pending_count(store)
    total = comp - 15 * pending
    covered = store.covered()
    if covered == store.rows * store.cols and pending == 0 and comp > 0:
        total += 250
    return total


def compute_stats(store):
    links = 0
    longest = 0
    sumlen = 0
    for color in range(1, MAX_COLOR + 1):
        length = store.link_len(color)
        if length > 0:
            links += 1
            sumlen += length
            if length > longest:
                longest = length
    covered = store.covered()
    grid = store.rows * store.cols
    basis = covered * 10000 // grid
    meanlen = sumlen // links if links > 0 else 0
    stats = {
        "links": links,
        "anchors": len(store.anchors),
        "covered": covered,
        "total": grid,
        "coverage_bp": basis,
        "longest": longest,
        "meanlen": meanlen,
        "pending": pending_count(store),
    }
    return stats


def format_stats(store):
    stats = compute_stats(store)
    top = ranking.format_top(store, 3)
    return (
        "STATS links=%d anchors=%d covered=%d total=%d coverage_bp=%d "
        "longest=%d meanlen=%d pending=%d top=%s"
        % (
            stats["links"],
            stats["anchors"],
            stats["covered"],
            stats["total"],
            stats["coverage_bp"],
            stats["longest"],
            stats["meanlen"],
            stats["pending"],
            top,
        )
    )
