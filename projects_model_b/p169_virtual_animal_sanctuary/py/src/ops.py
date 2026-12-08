"""Stateful sanctuary operations with policy and capacity enforcement."""

from domain import ACTIVE, CAPACITY, CONSERVATION_SCALE, build_animal, can_release
from lexer import LexError


class OperationEngine:
    """Applies validated requests to the registry, journaling each mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def rescue(self, args):
        """Admit a resident when the identifier is free and the habitat has room."""
        ident = args["id"]
        if self.registry.known(ident):
            raise LexError("DUP")
        habitat = args["habitat"]
        if self.registry.occupancy(habitat) >= CAPACITY[habitat]:
            raise LexError("CAPACITY")
        animal = build_animal(ident, args["species"], habitat, args["health"])
        self.journal.record(self.registry.snapshot())
        self.registry.add(animal)
        return "OK RESCUE id=%s species=%s habitat=%s wellness=%d health=%d" % (
            animal.ident, animal.species, animal.habitat,
            animal.wellness, animal.health)

    def care(self, args):
        """Apply a care session to an active resident."""
        animal = self.registry.get(args["id"])
        if animal is None:
            raise LexError("NOTFOUND")
        if animal.status != ACTIVE:
            raise LexError("STATE")
        self.journal.record(self.registry.snapshot())
        animal.apply_care(args["kind"], args["units"])
        return "OK CARE id=%s wellness=%d health=%d units=%d care=%d" % (
            animal.ident, animal.wellness, animal.health,
            args["units"], animal.care_units)

    def release(self, args):
        """Release a resident that clears the wellbeing floor."""
        animal = self.registry.get(args["id"])
        if animal is None:
            raise LexError("NOTFOUND")
        if not can_release(animal):
            raise LexError("STATE")
        self.journal.record(self.registry.snapshot())
        self.registry.mark_released(animal)
        total = self.registry.size()
        conservation = self.registry.released * CONSERVATION_SCALE // total if total else 0
        return "OK RELEASE id=%s status=%s conservation=%d" % (
            animal.ident, animal.status, conservation)
