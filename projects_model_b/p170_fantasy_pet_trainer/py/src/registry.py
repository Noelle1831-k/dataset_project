"""Indexed pet repository with aggregate counters and snapshot support."""

from domain import Pet

REGISTRY_CAP = 256


class Registry:
    """A compact indexed collection of live pets."""

    def __init__(self):
        self.pets = {}

    def count(self):
        return len(self.pets)

    def contains(self, pet_id):
        return pet_id in self.pets

    def get(self, pet_id):
        return self.pets.get(pet_id)

    def add(self, pet):
        """Insert a new pet unless the id or capacity is exhausted."""
        if pet.pet_id in self.pets or len(self.pets) >= REGISTRY_CAP:
            return False
        self.pets[pet.pet_id] = pet
        return True

    def replace(self, pet):
        """Replace an existing pet while preserving its key."""
        if pet.pet_id not in self.pets:
            return False
        self.pets[pet.pet_id] = pet
        return True

    def remove(self, pet_id):
        """Delete a pet and report whether it existed."""
        if pet_id not in self.pets:
            return False
        del self.pets[pet_id]
        return True

    def all_pets(self):
        return list(self.pets.values())

    def total_sum(self):
        total = 0
        for pet in self.pets.values():
            total += pet.total
        return total

    def snapshot(self):
        """Copy entities so journal entries cannot alias live mutations."""
        copies = {}
        for pet_id, pet in self.pets.items():
            copies[pet_id] = Pet(pet.pet_id, pet.species, pet.power, pet.speed, pet.bond)
        return copies

    def restore(self, snapshot):
        self.pets = snapshot
