"""Predicate scans, multi-key ordering and top-K leaderboard selection."""

from typing import Callable, List

from domain import Quest, TIERS
from registry import Registry


def by_difficulty(quests: List[Quest]) -> List[Quest]:
    """Order by score descending, then id ascending for stable ties."""
    return sorted(quests, key=lambda quest: (-quest.score(), quest.qid))


def leaderboard(registry: Registry, limit: int) -> List[Quest]:
    """Select the strongest quests under a caller-supplied size limit."""
    ranked = by_difficulty(registry.quests())
    return ranked[:limit]


def filter_quests(registry: Registry, predicate: Callable[[Quest], bool]) -> List[Quest]:
    """Scan the repository with an arbitrary domain predicate."""
    return [quest for quest in registry.quests() if predicate(quest)]


def tier_roster(registry: Registry, tier: str) -> List[Quest]:
    """Return every quest in one canonical tier, difficulty ordered."""
    if tier not in TIERS:
        return []
    return by_difficulty(filter_quests(registry, lambda quest: quest.tier() == tier))


def hardest(registry: Registry) -> int:
    """Return the leading score, or zero when the registry is empty."""
    ranked = by_difficulty(registry.quests())
    return ranked[0].score() if ranked else 0
