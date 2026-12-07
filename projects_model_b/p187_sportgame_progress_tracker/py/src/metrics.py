"""Integer statistical rollups and canonical output formatters."""

from domain import DomainError, ordered_records


class MetricsCalculator:
    """Computes report fields from a non-empty record collection."""

    def calculate(self, records):
        """Return deterministic aggregate metrics for one athlete."""
        ordered = ordered_records(records)
        if not ordered:
            raise DomainError("EMPTY")
        scores = [record.score for record in ordered]
        ordered_scores = sorted(scores)
        count = len(scores)
        total = sum(scores)
        mean = total // count
        if count % 2 == 0:
            median = (ordered_scores[count // 2 - 1] + ordered_scores[count // 2]) // 2
        else:
            median = ordered_scores[count // 2]
        best = max(scores)
        worst = min(scores)
        spread = best - worst
        consistency = 10000 - spread * 10
        minutes = sum(record.minutes for record in ordered)
        delta = ordered[-1].score - ordered[0].score
        outliers = sum(1 for score in scores if score * 5 < mean * 4)
        return {
            "games": count, "total": total, "mean": mean, "median": median,
            "best": best, "worst": worst, "spread": spread,
            "consistency": consistency, "minutes": minutes,
            "delta": delta, "outliers": outliers,
        }

    def format_report(self, athlete, stats):
        """Render the canonical REPORT line."""
        return (
            "REPORT athlete={} sport={} games={} total={} mean={} median={} "
            "best={} worst={} spread={} consistency={} minutes={} delta={} outliers={}"
        ).format(
            athlete.athlete_id, athlete.sport, stats["games"], stats["total"],
            stats["mean"], stats["median"], stats["best"], stats["worst"],
            stats["spread"], stats["consistency"], stats["minutes"],
            stats["delta"], stats["outliers"]
        )

    def format_rank(self, sport, total, rows):
        """Render a leaderboard header and position rows."""
        lines = ["RANK sport={} count={}".format(sport, total)]
        for position, row in enumerate(rows, start=1):
            lines.append(
                "RANK pos={} athlete={} best={} total={} games={}".format(
                    position, row["athlete"], row["best"], row["total"], row["games"]
                )
            )
        return lines
