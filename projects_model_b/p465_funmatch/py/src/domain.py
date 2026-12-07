"""Domain profiles, validated enums, invariants, and exact integer game scoring."""

from dataclasses import dataclass
from lexer import LexError

THEMES = ("animals", "sports", "emojis")
DIFFICULTIES = ("easy", "normal", "hard")
TARGET_PAIRS = {"easy": 6, "normal": 10, "hard": 15}
MULTIPLIERS = {"easy": 1, "normal": 2, "hard": 3}


@dataclass
class Player:
    """Mutable aggregate for one registered player's match history."""

    name: str
    theme: str
    difficulty: str
    best_score: int = 0
    last_score: int = 0
    games: int = 0
    completed_games: int = 0
    total_moves: int = 0
    total_matches: int = 0
    total_time_ms: int = 0


def validate_name(raw):
    """Canonicalize a public identifier and enforce its character set."""
    value = raw.strip().lower()
    if not value or len(value) > 24:
        raise LexError("NAME")
    for char in value:
        if not (("a" <= char <= "z") or ("0" <= char <= "9") or
                char in "_-"):
            raise LexError("NAME")
    return value


def validate_theme(raw):
    """Return a supported theme token or the dedicated theme error."""
    value = raw.lower()
    if value not in THEMES:
        raise LexError("THEME")
    return value


def validate_difficulty(raw):
    """Return a supported difficulty token or its dedicated error."""
    value = raw.lower()
    if value not in DIFFICULTIES:
        raise LexError("DIFFICULTY")
    return value


def make_player(name, theme, difficulty):
    """Build a fresh zero-stat profile from already validated tokens."""
    return Player(name=name, theme=theme, difficulty=difficulty)


def score_game(moves, matches, time_ms, difficulty):
    """Compute an exact non-negative score with no floating-point rounding."""
    target = TARGET_PAIRS[difficulty]
    base = matches * 100
    if matches == target:
        base += 400
    penalty = max(0, moves - matches) * 6 + (time_ms // 1000) * 2
    score = (base - penalty) * MULTIPLIERS[difficulty]
    return max(0, score)


def validate_game(player, moves, matches, time_ms):
    """Check game ranges, including the per-difficulty pair ceiling."""
    if moves < 1 or moves > 1000:
        raise LexError("MOVES")
    if matches < 0 or matches > TARGET_PAIRS[player.difficulty]:
        raise LexError("MATCHES")
    if time_ms < 1 or time_ms > 3_600_000:
        raise LexError("TIME")
    return True
