"""Statistical rollups and canonical output formatting."""


def player_line(player, radius):
    """Render one inspectable player record."""
    return "OK PLAYER id=%s team=%s weapon=%s hp=%d armor=%d kills=%d deaths=%d status=%s x=%d y=%d kits=%d score=%d" % (
        player.id, player.team, player.weapon, player.hp, player.armor,
        player.kills, player.deaths, player.status(), player.x, player.y,
        player.kits, player.score(radius))


class MetricsCalculator:
    """Compute integer-only aggregate match statistics."""

    def __init__(self, registry, tick, radius):
        self.registry = registry
        self.tick = tick
        self.radius = radius

    def summary(self):
        players = self.registry.all_sorted()
        count = len(players)
        health = sorted(player.hp for player in players)
        total = 0
        for value in health:
            total += value
        if count:
            average_x100 = total * 100 // count
            median = (health[count // 2] if count % 2 else
                      (health[count // 2 - 1] + health[count // 2]) // 2)
            p90_index = max(0, (9 * count + 9) // 10 - 1)
            p90 = health[p90_index]
            outliers = sum(1 for hp in health if hp * 100 < average_x100)
            top_score = max(player.score(self.radius) for player in players)
        else:
            average_x100 = median = p90 = top_score = outliers = 0
        return {
            "players": count,
            "alive": len(self.registry.alive()),
            "dead": self.registry.dead_count(),
            "avg_x100": average_x100,
            "median": median,
            "p90": p90,
            "min": health[0] if health else 0,
            "max": health[-1] if health else 0,
            "outliers": outliers,
            "kills": self.registry.total_kills(),
            "in_zone": sum(1 for player in players if player.in_zone(self.radius)),
            "top_score": top_score,
        }

    def render(self):
        data = self.summary()
        average = "%d.%02d" % (data["avg_x100"] // 100, data["avg_x100"] % 100)
        return ("OK STATS players=%d alive=%d dead=%d avg_hp=%s median_hp=%d "
                "p90_hp=%d min_hp=%d max_hp=%d outliers=%d kills=%d in_zone=%d "
                "top_score=%d tick=%d zone=%d") % (
                    data["players"], data["alive"], data["dead"], average,
                    data["median"], data["p90"], data["min"], data["max"],
                    data["outliers"], data["kills"], data["in_zone"],
                    data["top_score"], self.tick, self.radius)


def stats_line(registry, tick, radius):
    """Convenience wrapper for the CLI query branch."""
    return MetricsCalculator(registry, tick, radius).render()
