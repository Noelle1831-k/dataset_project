"""Indexed resident repository with habitat occupancy counters."""

from domain import ACTIVE, RELEASED, Animal


class Repository:
    """Owns the resident table plus the aggregate counters derived from it."""

    def __init__(self):
        self._animals = {}
        self._order = []
        self.active = 0
        self.released = 0
        self._occupancy = {}

    def add(self, animal):
        """Index a new resident; refuse duplicates by identifier."""
        if animal.ident in self._animals:
            return False
        self._animals[animal.ident] = animal
        self._order.append(animal.ident)
        self.active += 1
        self._occupancy[animal.habitat] = self._occupancy.get(animal.habitat, 0) + 1
        return True

    def get(self, ident):
        """Look up one resident, returning None when absent."""
        return self._animals.get(ident)

    def known(self, ident):
        return ident in self._animals

    def all(self):
        return list(self._animals.values())

    def occupancy(self, habitat):
        """Count residents currently held in a habitat."""
        return self._occupancy.get(habitat, 0)

    def mark_released(self, animal):
        """Move one resident from the active cohort to the released cohort."""
        if animal.status != ACTIVE:
            return False
        animal.status = RELEASED
        self.active -= 1
        self.released += 1
        self._occupancy[animal.habitat] -= 1
        return True

    def snapshot(self):
        """Capture a detached copy of the whole repository for rollback."""
        table = {}
        for ident, animal in self._animals.items():
            table[ident] = Animal(animal.ident, animal.species, animal.habitat,
                                  animal.health, animal.wellness,
                                  animal.status, animal.care_units)
        return {"table": table, "order": list(self._order), "active": self.active,
                "released": self.released, "occupancy": dict(self._occupancy)}

    def restore(self, snapshot):
        """Reinstate a previously captured repository snapshot."""
        self._animals = dict(snapshot["table"])
        self._order = list(snapshot["order"])
        self.active = snapshot["active"]
        self.released = snapshot["released"]
        self._occupancy = dict(snapshot["occupancy"])

    def size(self):
        return len(self._animals)
