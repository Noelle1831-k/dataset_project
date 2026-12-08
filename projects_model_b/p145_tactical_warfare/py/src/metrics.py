"""Integer statistical rollups and canonical output rendering."""

from domain import STATUS_ACTIVE


class MetricsCalculator:
    """Computes deterministic battlefield statistics without floating point."""

    def compute(self, units):
        values = sorted(unit.hp for unit in units)
        total = len(values)
        active = sum(1 for unit in units if unit.status == STATUS_ACTIVE)
        dead = total - active
        hp_sum = sum(values)
        average = hp_sum // total if total else 0
        median = values[(total - 1) // 2] if total else 0
        if total:
            rank = (9 * total + 9) // 10
            p90 = values[rank - 1]
        else:
            p90 = 0
        outliers = 0
        if average > 0:
            cutoff = average // 2
            outliers = sum(1 for value in values if value < cutoff)
        return {
            "total": total,
            "active": active,
            "dead": dead,
            "avg_hp": average,
            "median_hp": median,
            "p90_hp": p90,
            "outliers": outliers,
        }

    def top_side(self, registry):
        blue = registry.totals["blue"]["score"]
        red = registry.totals["red"]["score"]
        if blue > red:
            return "blue"
        if red > blue:
            return "red"
        return "tie"

    def stats_report(self, registry, parsed):
        if set(parsed.args) - {"mode"}:
            return None, "SYNTAX"
        stats = self.compute(list(registry.units.values()))
        top = self.top_side(registry)
        line = (f"STATS total={stats['total']} active={stats['active']} "
                f"dead={stats['dead']} avg_hp={stats['avg_hp']} "
                f"median_hp={stats['median_hp']} p90_hp={stats['p90_hp']} "
                f"outliers={stats['outliers']} top_side={top}")
        return [line], None


def dispatch_report(registry, parsed):
    """Select the REPORT mode and reject a missing or unknown mode."""
    mode = parsed.value("mode")
    if mode is None:
        return None, "SYNTAX"
    from search import build_leaderboard, build_units_report
    calculator = MetricsCalculator()
    if mode == "units":
        return build_units_report(registry, parsed)
    if mode == "leaderboard":
        return build_leaderboard(registry, parsed)
    if mode == "stats":
        return calculator.stats_report(registry, parsed)
    return None, "ARG"
