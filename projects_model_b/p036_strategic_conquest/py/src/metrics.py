"""Integer statistical rollups and canonical output renderers for reports."""
from domain import Province, province_status


def summarize_scores(scores: list[int]) -> dict:
    """Compute lower-median, floor mean, and nearest-rank p90 over integer scores."""
    if not scores:
        return {"mean": 0, "median": 0, "p90": 0, "total": 0}
    ordered = sorted(scores)
    count = len(ordered)
    total = sum(ordered)
    return {
        "mean": total // count,
        "median": ordered[(count - 1) // 2],
        "p90": ordered[((count - 1) * 90) // 100],
        "total": total,
    }


def render_province(province: Province) -> str:
    """Format a province record using stable key order."""
    return (
        f"PROVINCE id={province.pid} owner={province.owner} terrain={province.terrain} "
        f"garrison={province.garrison} value={province.value} status={province_status(province)}"
    )


def render_rank(position: int, row: dict) -> str:
    """Format one leaderboard row from a ranking dictionary."""
    return (
        f"RANK rank={position} owner={row['owner']} score={row['score']} "
        f"provinces={row['provinces']} armies={row['armies']} "
        f"strength={row['strength']} garrison={row['garrison']}"
    )


def report_header(registry_totals: tuple[int, int, int], ranking_count: int, summary: dict) -> str:
    """Build the compact report statistics header."""
    provinces, armies, _ = registry_totals
    return (
        f"OK REPORT owners={ranking_count} provinces={provinces} armies={armies} "
        f"mean_score={summary['mean']} median_score={summary['median']} "
        f"p90_score={summary['p90']}"
    )
