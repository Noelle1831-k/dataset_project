"""Integer statistical rollups and REPORT line formatting."""
from lexer import LexError, parse_id, require_keys


class MetricsCalculator:
    """Computes deterministic non-negative summary statistics."""

    def compute(self, values):
        """Return mean, median, nearest-rank p90 and outlier count."""
        ordered = sorted(values)
        count = len(ordered)
        if count == 0:
            return {"mean": 0, "median": 0, "p90": 0, "outliers": 0}
        total = 0
        for value in ordered:
            total += value
        mean = total // count
        if count % 2 == 1:
            median = ordered[count // 2]
        else:
            middle = count // 2
            median = (ordered[middle - 1] + ordered[middle]) // 2
        rank = ((9 * count + 9) // 10) - 1
        p90 = ordered[max(0, min(rank, count - 1))]
        outliers = 0
        for value in ordered:
            if value > 2 * mean:
                outliers += 1
        return {"mean": mean, "median": median, "p90": p90, "outliers": outliers}

    def report(self, repository, journal, args):
        """Render a global guild report or one hunter's detailed report."""
        require_keys(args, (), ("id",))
        if "id" in args:
            hunter_id = parse_id(args["id"])
            hunter = repository.get_hunter(hunter_id)
            if hunter is None:
                raise LexError("NO_HUNTER")
            stats = self.compute(journal.score_gains(hunter_id))
            return [
                f"REPORT {hunter_id} OK weapon={hunter['weapon']} "
                f"armor={hunter['armor']} rank={hunter['rank']} "
                f"hunts={hunter['hunts']} score={hunter['score']} "
                f"coins={hunter['coins']} mean={stats['mean']} "
                f"median={stats['median']} p90={stats['p90']} "
                f"outliers={stats['outliers']}"
            ]
        stats = self.compute(journal.score_gains())
        return [
            f"REPORT hunters={repository.hunter_count()} "
            f"hunts_total={repository.total_hunts()} "
            f"score_total={repository.total_score()} mean={stats['mean']} "
            f"median={stats['median']} p90={stats['p90']} "
            f"outliers={stats['outliers']}"
        ]


def render_summary(stats):
    """Small formatter kept independent from the report branch."""
    return (
        f"mean={stats['mean']} median={stats['median']} "
        f"p90={stats['p90']} outliers={stats['outliers']}"
    )
