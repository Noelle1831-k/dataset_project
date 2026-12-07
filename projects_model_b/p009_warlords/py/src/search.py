"""Predicate filtering, range scans and deterministic top-K ranking."""
from domain import Warlord


def rank_key(entity):
    """Descending power, then ascending canonical identity."""
    return (-entity.power(), entity.ident)


def filter_entries(registry, terrain, minimum_power):
    rows = [
        entity for entity in registry.active_entries()
        if entity.terrain == terrain and entity.power() >= minimum_power
    ]
    rows.sort(key=rank_key)
    return rows


def leaderboard_entries(registry, limit):
    rows = registry.active_entries()
    rows.sort(key=rank_key)
    return rows[:limit]


def range_scan(entities, low_power, high_power):
    """Inclusive power scan used by callers that need bounded queries."""
    selected = [entity for entity in entities
                if low_power <= entity.power() <= high_power]
    selected.sort(key=rank_key)
    return selected


def find_strongest(entities):
    if not entities:
        return None
    return min(entities, key=rank_key)


def power_values(entities):
    values = [entity.power() for entity in entities]
    values.sort()
    return values


def entity_power(entity):
    return entity.power()


def active_only(entity):
    return isinstance(entity, Warlord) and entity.active
