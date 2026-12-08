"""Indexed in-memory repository for vehicles and aggregate counters."""

from domain import DomainError


class Repository:
    """A small insertion-ordered vehicle store with indexed lookup."""

    def __init__(self):
        self._vehicles = {}
        self._order = []

    def count(self):
        return len(self._vehicles)

    def get(self, vehicle_id):
        """Return the vehicle for an id, or None when it is unknown."""
        return self._vehicles.get(vehicle_id)

    def add(self, vehicle):
        """Insert a new vehicle, preserving first-seen registration order."""
        if vehicle.id in self._vehicles:
            raise DomainError("EXISTS")
        if len(self._vehicles) >= 64:
            raise DomainError("CAPACITY")
        self._vehicles[vehicle.id] = vehicle
        self._order.append(vehicle.id)

    def remove(self, vehicle_id):
        """Remove a vehicle and report whether it was present."""
        if vehicle_id not in self._vehicles:
            return False
        del self._vehicles[vehicle_id]
        self._order.remove(vehicle_id)
        return True

    def replace(self, vehicle):
        """Replace a vehicle in place, used to replay journal snapshots."""
        self._vehicles[vehicle.id] = vehicle

    def values(self):
        """Return live vehicles in deterministic registration order."""
        return [self._vehicles[vehicle_id] for vehicle_id in self._order]

    def counter(self):
        """Return fleet-level service and cost counters."""
        total_services = sum(vehicle.services for vehicle in self.values())
        total_cost = sum(vehicle.cost for vehicle in self.values())
        return {"vehicles": self.count(), "services": total_services, "cost": total_cost}
