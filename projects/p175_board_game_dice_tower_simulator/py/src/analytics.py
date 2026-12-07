"""Aggregate statistics, integer means/medians and report formatting."""

import ranking
import mutations
import query


def mean_score(total, count):
    """Floor-average over non-negative totals; 0 for an empty field."""
    if count <= 0:
        return 0
    return total // count


def median_score(players):
    """Lower-middle median of player scores, integer-only."""
    if not players:
        return 0
    scored = query.filter_by_score(players, 0)
    values = sorted(player.score for player in scored)
    size = len(values)
    mid = size // 2
    if size % 2 == 1:
        return values[mid]
    return (values[mid - 1] + values[mid]) // 2


def score_extremes(players):
    """Best/worst scores under the ranking key via a fold."""
    if not players:
        return 0, 0
    best = players[0]
    for player in players:
        best = ranking.upsert_best([best], player)
    ordered = ranking.rank_players(players)
    return best.score, ordered[-1].score


def build_stats(game):
    """Collect the numeric bundle printed by STATS."""
    players = game.players
    count = len(players)
    total = mutations.total_score(players)
    high, low = score_extremes(players)
    mean = mean_score(total, count)
    median = median_score(players)
    return count, len(game.rolls), total, high, low, mean, median


def stats_line(game):
    """Format the single-line STATS response."""
    count, rolls, total, high, low, mean, median = build_stats(game)
    return "OK STATS %d %d %d %d %d %d %d" % (
        count, rolls, total, high, low, mean, median)
