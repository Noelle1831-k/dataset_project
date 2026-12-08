"""Indexed in-memory repository for trip records."""
from typing import Dict, List

from domain import DomainError, MODES, Trip


class Repository:
    """Primary-keyed trip store with snapshot support."""

    def __init__(self) -> None:
        self._items: Dict[str, Trip] = {}

    def contains(self, trip_id: str) -> bool:
        return trip_id in self._items

    def add(self, trip: Trip) -> None:
        if trip.id in self._items:
            raise DomainError("ERR DUP_ID")
        self._items[trip.id] = trip

    def get(self, trip_id: str) -> Trip:
        if trip_id not in self._items:
            raise DomainError("ERR NOT_FOUND")
        return self._items[trip_id]

    def replace(self, trip: Trip) -> None:
        if trip.id not in self._items:
            raise DomainError("ERR NOT_FOUND")
        self._items[trip.id] = trip

    def remove(self, trip_id: str) -> None:
        if trip_id not in self._items:
            raise DomainError("ERR NOT_FOUND")
        del self._items[trip_id]

    def all_trips(self) -> List[Trip]:
        return list(self._items.values())

    def size(self) -> int:
        return len(self._items)

    def snapshot(self) -> List[Trip]:
        return list(self._items.values())

    def restore(self, trips: List[Trip]) -> None:
        self._items = {trip.id: trip for trip in trips}

    def mode_counts(self) -> Dict[str, int]:
        counts = {mode: 0 for mode in MODES}
        for trip in self._items.values():
            counts[trip.mode] += 1
        return counts
