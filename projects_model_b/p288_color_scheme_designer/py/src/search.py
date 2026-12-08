"""Predicate filters, range scans, and deterministic top-K ranking."""
from typing import List

from domain import Color


def filter_palette(colors: List[Color], role: str, low: int, high: int) -> List[Color]:
    """Select role and luminance matches, then sort by identifier."""
    selected = [
        color for color in colors
        if (role == "ALL" or color.role == role) and low <= color.lum <= high
    ]
    return sorted(selected, key=lambda color: color.ident)


def leaderboard(colors: List[Color], limit: int) -> List[Color]:
    """Rank by score descending with lexical ID ascending as tie-break."""
    ordered = sorted(colors, key=lambda color: (-color.score, color.ident))
    return ordered[:max(0, limit)]


def luminance_extremes(colors: List[Color]):
    """Return the minimum and maximum luminance, or zeros for no entries."""
    if not colors:
        return 0, 0
    values = [color.lum for color in colors]
    return min(values), max(values)
