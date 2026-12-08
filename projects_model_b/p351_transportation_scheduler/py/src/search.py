"""Predicate filtering, deterministic sorting, and best-plan search."""
from typing import Dict, List, Optional, Tuple

from domain import Trip, score_of


def filter_trips(trips: List[Trip], criteria: Dict[str, object]) -> List[Trip]:
    """Select matching trips ordered by duration, cost, then id."""
    selected: List[Trip] = []
    for trip in trips:
        mode = criteria.get("mode")
        origin = criteria.get("origin")
        destination = criteria.get("destination")
        max_duration = criteria.get("max_duration")
        max_cost = criteria.get("max_cost")
        if mode is not None and trip.mode != mode:
            continue
        if origin is not None and trip.origin != origin:
            continue
        if destination is not None and trip.destination != destination:
            continue
        if max_duration is not None and trip.duration_min > max_duration:
            continue
        if max_cost is not None and trip.cost_cents > max_cost:
            continue
        selected.append(trip)
    selected.sort(key=lambda trip: (trip.duration_min, trip.cost_cents, trip.id))
    return selected


def plan_best(
    trips: List[Trip], origin: str, destination: str, max_duration: int, budget: int
) -> Optional[Tuple[Trip, int]]:
    """Return the lowest score, id-tied eligible trip."""
    candidates: List[Tuple[int, str, Trip]] = []
    for trip in trips:
        if trip.origin != origin or trip.destination != destination:
            continue
        if trip.duration_min > max_duration or trip.cost_cents > budget:
            continue
        candidates.append((score_of(trip), trip.id, trip))
    if not candidates:
        return None
    candidates.sort(key=lambda item: (item[0], item[1]))
    best = candidates[0]
    return best[2], best[0]
