"""Predicate filtering and deterministic sport leaderboards."""

from domain import DomainError, validate_sport


def collect_sport_rows(repository, sport):
    """Scan registered athletes for sport aggregate rows."""
    rows = []
    for athlete in repository.athletes.values():
        if athlete.sport != sport or not athlete.records:
            continue
        scores = [record.score for record in athlete.records.values()]
        rows.append({
            "athlete": athlete.athlete_id,
            "best": max(scores),
            "total": sum(scores),
            "games": len(scores),
        })
    return rows


def order_rows(rows):
    """Sort by best desc, total desc, then athlete id asc."""
    return sorted(rows, key=lambda row: (-row["best"], -row["total"], row["athlete"]))


class RankingService:
    """Builds a bounded leaderboard without exposing internal maps."""

    def __init__(self, repository):
        self.repository = repository

    def leaderboard(self, sport, limit):
        """Return total row count and the requested top slice."""
        validate_sport(sport)
        rows = collect_sport_rows(self.repository, sport)
        if not rows:
            raise DomainError("EMPTY")
        ordered = order_rows(rows)
        return len(ordered), ordered[:limit]
