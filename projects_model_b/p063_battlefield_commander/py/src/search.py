"""Predicate filtering, multi-key ordering and top-K selection."""

from typing import Any, Dict, List, Optional

from domain import Squad


def passes_filters(squad: Squad, filters: Dict[str, Any]) -> bool:
    """Evaluate the AND-combined roster predicates with early exits."""
    if "type" in filters and squad.unit != filters["type"]:
        return False
    if "stance" in filters and squad.stance != filters["stance"]:
        return False
    if "sector" in filters and squad.sector != filters["sector"]:
        return False
    if "min_strength" in filters and squad.strength < filters["min_strength"]:
        return False
    if "max_strength" in filters and squad.strength > filters["max_strength"]:
        return False
    return True


def rank_squads(squads: List[Squad], mode: str) -> List[Squad]:
    """Order squads by an explicit descending or name key with stable ties."""
    if mode == "name":
        return sorted(squads, key=lambda s: s.sid)
    if mode == "strength":
        return sorted(squads, key=lambda s: (-s.strength, s.sid))
    return sorted(squads, key=lambda s: (-s.score(), -s.strength, s.sid))


def query(registry: Any, filters: Dict[str, Any], mode: str, top: Optional[int]) -> List[Squad]:
    """Filter the repository, sort deterministically and retain the leading K."""
    selected = [s for s in registry.squads.values() if passes_filters(s, filters)]
    ranked = rank_squads(selected, mode)
    if top is not None:
        return ranked[:top]
    return ranked
