"""Predicate scans, stable province ordering, and owner leaderboard ranking."""
from domain import Province, province_status
from registry import Registry


def matches_province(province: Province, filters: dict) -> bool:
    """Evaluate the optional conjunctive filter set against one province."""
    owner = filters.get("owner")
    terrain = filters.get("terrain")
    status = filters.get("status")
    minimum = filters.get("min_garrison")
    if owner is not None and province.owner != owner:
        return False
    if terrain is not None and province.terrain != terrain:
        return False
    if status is not None and province_status(province) != status:
        return False
    if minimum is not None and province.garrison < minimum:
        return False
    return True


def filter_provinces(registry: Registry, filters: dict) -> list[Province]:
    """Return matching provinces in ascending map-index order."""
    selected = [p for p in registry.provinces.values() if matches_province(p, filters)]
    selected.sort(key=lambda province: province.index)
    return selected


def collect_rankings(registry: Registry) -> list[dict]:
    """Score each owner and sort by score descending, then owner ascending."""
    rankings = []
    for owner in registry.owner_names():
        provinces = [p for p in registry.provinces.values() if p.owner == owner]
        armies = [a for a in registry.armies.values() if a.owner == owner]
        value_sum = sum(p.value for p in provinces)
        strength_sum = sum(a.strength for a in armies)
        score = value_sum * 10 + strength_sum * 3 + len(provinces) * 2
        rankings.append({
            "owner": owner,
            "score": score,
            "provinces": len(provinces),
            "armies": len(armies),
            "strength": strength_sum,
            "garrison": sum(p.garrison for p in provinces),
        })
    rankings.sort(key=lambda row: (-row["score"], row["owner"]))
    return rankings


def apply_top(rankings: list[dict], top: int) -> list[dict]:
    """Limit a ranking list; zero means all rows."""
    return rankings if top == 0 else rankings[:top]
