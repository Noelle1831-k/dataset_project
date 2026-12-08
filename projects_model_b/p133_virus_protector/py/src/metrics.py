"""Integer statistical rollups and stable protocol output formatters."""


class MetricsCalculator:
    """Computes fleet-wide risk, threat and zone summaries."""

    @staticmethod
    def calculate(items):
        """Return a dictionary of exact integer statistics for a snapshot."""
        risks = sorted(item.risk for item in items)
        total = len(items)
        if total == 0:
            return {"total": 0, "active": 0, "quarantined": 0,
                    "avg": 0, "median": 0, "p90": 0, "min": 0, "max": 0,
                    "threats": 0, "high": 0, "zones": 0}
        active = sum(1 for item in items if not item.quarantined)
        median = risks[total // 2]
        if total % 2 == 0:
            median = (risks[total // 2 - 1] + median) // 2
        p90 = risks[(9 * (total - 1)) // 10]
        return {
            "total": total,
            "active": active,
            "quarantined": total - active,
            "avg": sum(risks) // total,
            "median": median,
            "p90": p90,
            "min": risks[0],
            "max": risks[-1],
            "threats": sum(item.threats for item in items),
            "high": sum(1 for item in items if item.risk >= 8000),
            "zones": len({item.zone for item in items}),
        }


def render_row(item):
    """Canonical filter row including the derived status token."""
    return (f"ROW {item.id} {item.zone} {item.risk} "
            f"{item.threats} {item.status}")


def render_rank(position, item):
    """One-based leaderboard display row."""
    return f"RANK {position} {item.id} {item.risk} {item.threats}"


def render_report(data):
    """Three-line aggregate report with fixed field order."""
    return [
        (f"REPORT total={data['total']} active={data['active']} "
         f"quarantined={data['quarantined']}"),
        (f"RISK avg={data['avg']} median={data['median']} "
         f"p90={data['p90']} min={data['min']} max={data['max']}"),
        (f"THREATS total={data['threats']} high={data['high']} "
         f"zones={data['zones']}"),
    ]
