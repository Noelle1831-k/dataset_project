"""Indexed ship repository and aggregate counters."""
from __future__ import annotations
from domain import MAX_SHIPS, Ship, restore_ship, snapshot_ship
from lexer import InputError

class Registry:
    """Owns all ships and the identifier index."""
    def __init__(self) -> None:
        self.ships: dict[str, Ship] = {}

    def add(self, ship: Ship) -> None:
        """Insert a unique ship or raise a domain error."""
        if ship.ident in self.ships:
            raise InputError("DUPLICATE")
        if len(self.ships) >= MAX_SHIPS:
            raise InputError("LIMIT")
        self.ships[ship.ident] = ship

    def lookup(self, ident: str) -> Ship:
        """Resolve an identifier deterministically."""
        ship = self.ships.get(ident)
        if ship is None:
            raise InputError("NOT_FOUND")
        return ship

    def count(self) -> int:
        """Return the indexed fleet size."""
        return len(self.ships)

    def all_ships(self) -> list[Ship]:
        """Return ships in stable identifier order."""
        return [self.ships[key] for key in sorted(self.ships)]

    def counts(self) -> dict[str, int]:
        """Aggregate statuses without mutating state."""
        result = {"ready": 0, "deployed": 0, "destroyed": 0, "damaged": 0}
        for ship in self.ships.values():
            result[ship.status] += 1
            if ship.status != "destroyed" and ship.hull < ship.max_hull:
                result["damaged"] += 1
        return result

    def export(self) -> list[dict]:
        """Copy entities for a rollback snapshot."""
        return [snapshot_ship(self.ships[key]) for key in sorted(self.ships)]

    def import_snapshot(self, rows: list[dict]) -> None:
        """Replace the registry from a snapshot."""
        self.ships = {row["ident"]: restore_ship(row) for row in rows}
