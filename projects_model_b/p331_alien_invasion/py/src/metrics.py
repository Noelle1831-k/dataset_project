"""Integer statistical rollups and canonical REPORT rendering."""
from domain import threat_band
from search import threat_order


def calculate(registry, score):
    """Compute active-power distribution using only integer arithmetic."""
    active = registry.active()
    values = sorted(alien.power for alien in active)
    count = len(values)
    total = sum(values)
    mean_bp = (total * 10000) // count if count else 0
    median = 0
    p90 = 0
    if count:
        if count % 2:
            median = values[count // 2]
        else:
            median = (values[count // 2 - 1] + values[count // 2]) // 2
        p90 = values[((count - 1) * 90) // 100]
    top = threat_order(active)[0] if active else None
    return {"count": count, "total": total, "mean_bp": mean_bp,
            "max": values[-1] if values else 0, "median": median,
            "p90": p90, "threat": threat_band(total),
            "sectors": registry.sector_counts(), "top": top, "score": score}


def render_report(state):
    """Render the multi-line report expected by every language port."""
    stats = calculate(state.registry, state.score)
    lines = [
        "REPORT base=" + state.base + " difficulty=" + str(state.difficulty)
        + " revision=" + str(state.revision),
        "COUNTS total=" + str(len(state.registry.items)) + " active="
        + str(stats["count"]) + " down="
        + str(len(state.registry.items) - stats["count"]),
        "SCORE total=" + str(stats["score"]),
        "POWER total=" + str(stats["total"]) + " mean_bp="
        + str(stats["mean_bp"]) + " max=" + str(stats["max"]) + " median="
        + str(stats["median"]) + " p90=" + str(stats["p90"]),
        "THREAT=" + stats["threat"],
    ]
    sectors = sorted(stats["sectors"].items())
    lines.append("SECTOR " + (" ".join(k + "=" + str(v) for k, v in sectors)
                             if sectors else "none"))
    top = stats["top"]
    lines.append("TOP none" if top is None else
                 "TOP id=" + str(top.ident) + " power=" + str(top.power)
                 + " type=" + top.kind)
    return lines
