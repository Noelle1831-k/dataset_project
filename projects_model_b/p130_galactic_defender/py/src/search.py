"""Predicate scans, deterministic ordering and leaderboard selection."""

from __future__ import annotations

from domain import ACTIVE


def metric_value(pilot, metric: str) -> int:
    """Map a public ranking metric to its exact integer field."""
    if metric == "score":
        return pilot.score
    if metric == "kills":
        return pilot.kills
    if metric == "hull":
        return pilot.hull
    raise ValueError("metric")


def rank_pilots(pilots: list, metric: str, limit: int) -> list:
    """Sort by metric descending then id ascending, returning top K."""
    ordered = sorted(pilots, key=lambda p: (-metric_value(p, metric), p.ident))
    return ordered[:limit]


def active_pilots(pilots: list) -> list:
    """Filter to operational pilots using a status predicate."""
    return [pilot for pilot in pilots if pilot.status == ACTIVE and pilot.hull > 0]


def open_sectors(sectors: list) -> list:
    """Filter to sectors that have not been cleared."""
    return [sector for sector in sectors if sector.status != "CLEARED"]


def count_status(items: list, status: str) -> int:
    """Count entities in a named lifecycle state."""
    total = 0
    for item in items:
        if item.status == status:
            total += 1
    return total


def total_power(pilots: list) -> int:
    """Compact aggregate demonstrating bounded range scanning."""
    total = 0
    for pilot in pilots:
        total += pilot.ship * pilot.hull
    return total
