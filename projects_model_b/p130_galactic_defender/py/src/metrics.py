"""Integer statistical rollups and canonical output formatters."""

from __future__ import annotations

from search import active_pilots, count_status, total_power


def floor_mean(total: int, count: int) -> int:
    """Non-negative integer mean with an empty-safe guard."""
    if count <= 0:
        return 0
    return total // count


def lower_median(values: list[int]) -> int:
    """Exact lower median without floating-point rounding."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def compute_stats(pilots: list, sectors: list, history: int) -> dict:
    """Build one deterministic stats record from registry aggregates."""
    scores = [pilot.score for pilot in pilots]
    hulls = [pilot.hull for pilot in pilots]
    active = active_pilots(pilots)
    kills = sum(pilot.kills for pilot in pilots)
    cleared = count_status(sectors, "CLEARED")
    return {
        "pilots": len(pilots),
        "active": len(active),
        "sectors": len(sectors),
        "cleared": cleared,
        "kills": kills,
        "mean_score": floor_mean(sum(scores), len(scores)),
        "median_score": lower_median(scores),
        "mean_hull": floor_mean(sum(hulls), len(hulls)),
        "power": total_power(active),
        "history": history,
    }


def format_stats(stats: dict) -> str:
    """Render a stable single-line key=value summary."""
    return (
        f"STATS pilots={stats['pilots']} active={stats['active']} "
        f"sectors={stats['sectors']} cleared={stats['cleared']} "
        f"kills={stats['kills']} mean_score={stats['mean_score']} "
        f"median_score={stats['median_score']} mean_hull={stats['mean_hull']} "
        f"power={stats['power']} history={stats['history']}"
    )


def format_rank_row(place: int, pilot, metric: str) -> str:
    """Render one rank line; the caller already ordered ties."""
    return (
        f"{place} pilot={pilot.ident} metric={metric} "
        f"value={pilot.score if metric == 'score' else pilot.kills if metric == 'kills' else pilot.hull} "
        f"score={pilot.score} kills={pilot.kills} hull={pilot.hull} "
        f"status={pilot.status}"
    )
