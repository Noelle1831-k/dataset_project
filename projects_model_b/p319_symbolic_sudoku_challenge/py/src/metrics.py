"""Integer scoring, statistical rollups and canonical output formatters."""

SOLVED_BONUS = 1000
DIFFICULTY_BONUS = {"EASY": 300, "MEDIUM": 500, "HARD": 800}


def progress_percent(filled):
    """Integer completion percentage over 81 cells."""
    return (filled * 100) // 81


def calculate_score(filled, difficulty, moves, hints, undos, solved):
    """Compute a non-negative exact integer score."""
    raw = filled * 10 + DIFFICULTY_BONUS[difficulty]
    if solved:
        raw += SOLVED_BONUS
    raw -= moves * 2 + hints * 15 + undos * 5
    return max(0, raw)


def format_check(status, filled, errors, candidates, score):
    """Render the canonical CHECK response."""
    return (f"CHECK status={status} filled={filled} errors={errors} "
            f"candidates={candidates} score={score}")


def format_stats(difficulty, filled, errors, candidates, moves, hints, undos, score, solved):
    """Render the canonical STATS response."""
    return (f"STATS difficulty={difficulty.lower()} filled={filled} empty={81 - filled} "
            f"errors={errors} candidates={candidates} moves={moves} hints={hints} "
            f"undos={undos} progress={progress_percent(filled)} score={score} "
            f"solved={1 if solved else 0}")
