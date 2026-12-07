"""Predicate filtering, multi-key ranking, and top-K selection."""
from domain import building_score

def filter_buildings(registry, kind=None, min_level=1):
    """Return matching buildings in ascending id order."""
    matches = []
    for item in registry.buildings.values():
        if kind is not None and item["type"] != kind:
            continue
        if item["level"] < min_level:
            continue
        matches.append(item)
    matches.sort(key=lambda item: item["id"])
    return matches

def rank_buildings(registry, top=3):
    """Return top-scoring buildings with deterministic id tie-breaking."""
    items = list(registry.buildings.values())
    items.sort(key=lambda item: (-building_score(item), item["id"]))
    return items[:top]

def range_scan(registry, low_level, high_level):
    result = []
    for item in registry.ordered():
        if item["level"] >= low_level and item["level"] <= high_level:
            result.append(item)
    return result
