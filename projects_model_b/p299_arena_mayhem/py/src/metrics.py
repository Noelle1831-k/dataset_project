"""Integer statistical rollups and the canonical REPORT formatter."""

from domain import ALIVE, DOWN, TEAMS


def percentile(values, pct):
    """Nearest lower-rank percentile over sorted integer values."""
    if not values:
        return 0
    index = (pct * (len(values) - 1)) // 100
    return values[index]


class MetricsCalculator:
    """Compute score distribution and population counters without floats."""

    def __init__(self, registry):
        self.registry = registry

    def compute(self):
        """Return the complete deterministic report payload."""
        players = self.registry.all_players()
        scores = sorted(player.score for player in players)
        count = len(players)
        total = sum(scores)
        average = total // count if count else 0
        outliers = 0
        if average > 0:
            for score in scores:
                if score > average * 2:
                    outliers += 1
        return {
            "players": count,
            "alive": sum(1 for player in players if player.status == ALIVE),
            "down": sum(1 for player in players if player.status == DOWN),
            "red": sum(1 for player in players if player.team == TEAMS[0]),
            "blue": sum(1 for player in players if player.team == TEAMS[1]),
            "total": total,
            "avg": average,
            "median": percentile(scores, 50),
            "p25": percentile(scores, 25),
            "p75": percentile(scores, 75),
            "max": max(scores) if scores else 0,
            "min": min(scores) if scores else 0,
            "outliers": outliers,
        }

    def report(self, tick):
        """Format exactly one REPORT line from current arena metrics."""
        data = self.compute()
        return (
            "REPORT players={players} alive={alive} down={down} red={red} "
            "blue={blue} tick={tick} total_score={total} avg_score={avg} "
            "median={median} p25={p25} p75={p75} max={max} min={min} "
            "outliers={outliers}"
        ).format(tick=tick, **data)
