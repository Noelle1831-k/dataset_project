"""Predicate filtering, multi-key ordering, and top-K leaderboard selection."""

from lexer import LexError, allow_only, parse_uint
from domain import validate_difficulty, validate_theme
import metrics


def matches_filters(player, theme, difficulty, min_score):
    """Evaluate all optional predicates with short-circuit conjunctions."""
    if theme is not None and player.theme != theme:
        return False
    if difficulty is not None and player.difficulty != difficulty:
        return False
    if player.best_score < min_score:
        return False
    return True


def sort_for_filter(players):
    """Order filtered rows by best score descending, then name ascending."""
    return sorted(players, key=lambda player: (-player.best_score, player.name))


def rank_for_board(players, min_games):
    """Order board candidates by score, games, and finally canonical name."""
    eligible = [player for player in players if player.games >= min_games]
    return sorted(eligible, key=lambda player: (
        -player.best_score, -player.games, player.name))


def handle_filter(fields, repository):
    """Validate FILTER options and delegate presentation to metrics."""
    allow_only(fields, ("theme", "difficulty", "min_score"))
    theme = validate_theme(fields["theme"]) if "theme" in fields else None
    difficulty = (validate_difficulty(fields["difficulty"])
                  if "difficulty" in fields else None)
    min_score = parse_uint(fields["min_score"]) if "min_score" in fields else 0
    selected = [player for player in repository.all_players()
                if matches_filters(player, theme, difficulty, min_score)]
    return metrics.render_filter(sort_for_filter(selected))


def handle_leaderboard(fields, repository):
    """Validate LEADERBOARD options and return a rendered top-K table."""
    allow_only(fields, ("top", "theme", "difficulty", "min_games"))
    if "top" not in fields:
        raise LexError("ARG")
    top = parse_uint(fields["top"])
    if top < 1 or top > 10:
        raise LexError("TOP")
    theme = validate_theme(fields["theme"]) if "theme" in fields else None
    difficulty = (validate_difficulty(fields["difficulty"])
                  if "difficulty" in fields else None)
    min_games = parse_uint(fields["min_games"]) if "min_games" in fields else 0
    selected = [player for player in repository.all_players()
                if (theme is None or player.theme == theme)
                and (difficulty is None or player.difficulty == difficulty)]
    ranked = rank_for_board(selected, min_games)[:top]
    return metrics.render_leaderboard(ranked)
