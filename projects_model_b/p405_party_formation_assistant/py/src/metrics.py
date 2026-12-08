"""Statistical rollups and canonical output formatters."""

from search import top_entry


def mean_of(values):
    """Integer floor mean; zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Integer median: middle element, or floored midpoint of two middles."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def build_stats(repo):
    """Aggregate roster and party statistics."""
    chars = [ch for ch in repo.chars if ch.active]
    powers = [ch.power for ch in chars]
    syncs = [ch.synergy for ch in chars]
    best = top_entry(repo)
    return {
        "chars": len(chars),
        "parties": repo.count_parties(),
        "mean_power": mean_of(powers),
        "median_power": median_of(powers),
        "mean_sync": mean_of(syncs),
        "top_score": best["score"] if best is not None else 0,
        "top_pid": best["pid"] if best is not None else "NONE",
    }


def render_stats(stats):
    """Canonical STATS line."""
    return (
        "OK STATS chars=%d parties=%d mean_power=%d median_power=%d mean_sync=%d top_score=%d top_pid=%s"
        % (
            stats["chars"],
            stats["parties"],
            stats["mean_power"],
            stats["median_power"],
            stats["mean_sync"],
            stats["top_score"],
            stats["top_pid"],
        )
    )


def render_rank(index, entry):
    """One leaderboard row."""
    return "RANK %d pid=%s score=%d roles=%d harmony=%d" % (
        index,
        entry["pid"],
        entry["score"],
        entry["roles"],
        entry["harmony"],
    )
