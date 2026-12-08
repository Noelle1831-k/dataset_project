"""Integer statistical rollups and canonical output formatters."""
from typing import Dict, List, Tuple

from domain import MODES, Trip, score_of


def _median(values: List[int]) -> int:
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def _p90(values: List[int]) -> int:
    if not values:
        return 0
    ordered = sorted(values)
    index = ((9 * len(ordered) + 9) // 10) - 1
    return ordered[index]


def calculate(trips: List[Trip]) -> Dict[str, int]:
    """Compute non-negative integer aggregates for a trip set."""
    count = len(trips)
    total_distance = sum(trip.distance_m for trip in trips)
    total_duration = sum(trip.duration_min for trip in trips)
    total_cost = sum(trip.cost_cents for trip in trips)
    mean_cost = total_cost // count if count else 0
    costs = [trip.cost_cents for trip in trips]
    durations = [trip.duration_min for trip in trips]
    outliers = sum(1 for cost in costs if cost > 2 * mean_cost)
    counts = {mode: 0 for mode in MODES}
    for trip in trips:
        counts[trip.mode] += 1
    result = {
        "count": count,
        "total_distance_m": total_distance,
        "total_duration_min": total_duration,
        "total_cost_cents": total_cost,
        "mean_cost_cents": mean_cost,
        "median_cost_cents": _median(costs),
        "p90_duration_min": _p90(durations),
        "outliers": outliers,
    }
    for mode in MODES:
        result[mode] = counts[mode]
    return result


def format_filter(trips: List[Trip]) -> List[str]:
    lines = [f"FILTER count={len(trips)}"]
    for trip in trips:
        lines.append(
            f"TRIP id={trip.id} mode={trip.mode} origin={trip.origin} "
            f"destination={trip.destination} distance_m={trip.distance_m} "
            f"duration_min={trip.duration_min} cost_cents={trip.cost_cents} seats={trip.seats}"
        )
    return lines


def format_plan(trip: Trip, score: int) -> List[str]:
    return [
        f"PLAN id={trip.id} score={score} mode={trip.mode} "
        f"duration_min={trip.duration_min} cost_cents={trip.cost_cents}"
    ]


def format_report(trips: List[Trip]) -> List[str]:
    stats = calculate(trips)
    ordered: List[Tuple[str, int]] = [
        (key, stats[key])
        for key in (
            "count",
            "total_distance_m",
            "total_duration_min",
            "total_cost_cents",
            "mean_cost_cents",
            "median_cost_cents",
            "p90_duration_min",
            "outliers",
            "bus",
            "car",
            "rail",
            "walk",
        )
    ]
    body = " ".join(f"{key}={value}" for key, value in ordered)
    return [f"REPORT {body}"]
