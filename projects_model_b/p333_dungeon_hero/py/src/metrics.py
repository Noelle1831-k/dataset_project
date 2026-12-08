"""Integer-only aggregate statistics and canonical report formatters."""


class MetricsCalculator:
    """Computes mean, median, p90, MAD and outlier counts for a roster."""

    def calculate(self, heroes):
        """Return a statistics dictionary; the roster is never empty here."""
        scores = sorted(hero["score"] for hero in heroes)
        count = len(scores)
        total = sum(scores)
        mean = total // count
        middle = count // 2
        if count % 2:
            median = scores[middle]
        else:
            median = (scores[middle - 1] + scores[middle]) // 2
        p90 = scores[(count - 1) * 9 // 10]
        deviation = sum(abs(score - mean) for score in scores) // count
        outliers = sum(1 for score in scores if score > mean + 2 * deviation)
        return {"n": count, "sum": total, "mean": mean, "median": median,
                "p90": p90, "mad": deviation, "outliers": outliers,
                "min": scores[0], "max": scores[-1]}


def format_hero(hero):
    """Render one compact hero record for filter output."""
    return ("HERO id=%s class=%s status=%s hp=%d score=%d"
            % (hero["id"], hero["class"], hero["status"], hero["hp"], hero["score"]))


def format_rank(index, hero):
    """Render one leaderboard position."""
    return ("RANK %d id=%s class=%s score=%d gold=%d hp=%d"
            % (index, hero["id"], hero["class"], hero["score"],
               hero["gold"], hero["hp"]))


def format_report(hero):
    """Render the full persisted record for REPORT."""
    return ("REPORT id=%s class=%s status=%s hp=%d max_hp=%d atk=%d def=%d "
            "gold=%d floor=%d turns=%d kills=%d score=%d"
            % (hero["id"], hero["class"], hero["status"], hero["hp"],
               hero["max_hp"], hero["atk"], hero["def"], hero["gold"],
               hero["floor"], hero["turns"], hero["kills"], hero["score"]))


def format_stats(stats):
    """Render the deterministic aggregate line."""
    return ("STATS n=%d sum=%d mean=%d median=%d p90=%d mad=%d outliers=%d "
            "min=%d max=%d"
            % (stats["n"], stats["sum"], stats["mean"], stats["median"],
               stats["p90"], stats["mad"], stats["outliers"],
               stats["min"], stats["max"]))
