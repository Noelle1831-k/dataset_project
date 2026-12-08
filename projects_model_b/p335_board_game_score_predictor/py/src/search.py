"""Predicate scans, multi-key ranking, and bounded top-K selection."""

from domain import projection


def range_scores(registry, game_code, low=0, high=1000):
    """Filter the game ledger through an inclusive score window."""
    values = registry.scores_for(game_code)
    return [score for score in values if low <= score <= high]


def rank_players(registry, game_code):
    """Sort game players by four-seat projection then ascending ID."""
    players = registry.players_for_game(game_code)
    ranking = []
    for player in players:
        ranking.append((player.player_id, projection(player, 4)))
    ranking.sort(key=lambda entry: (-entry[1], entry[0]))
    return ranking


def top_k(ranking, limit):
    """Retain at most limit leading entries without changing order."""
    if limit < 1:
        return []
    return ranking[:limit]


def build_leaderboard(registry, game_code, limit=5):
    """Render the canonical header and its bounded rank rows."""
    selected = top_k(rank_players(registry, game_code), limit)
    lines = ["LEADERBOARD {} {}".format(game_code, len(selected))]
    for position, entry in enumerate(selected, start=1):
        lines.append("RANK {} {} {}".format(position, entry[0], entry[1]))
    return lines
