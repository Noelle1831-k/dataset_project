"""Stateful pet operations, policy checks, and milestone alerts."""

from domain import MAX_STAT, MAX_TRAIN, MILESTONE, build_pet, clamp_stat, skill_name
from lexer import parse_int, species_code, skill_code, valid_id
from registry import REGISTRY_CAP


def decode(raw, low, high):
    """Decode a bounded integer and return a stable error code when invalid."""
    ok, value = parse_int(raw)
    if not ok:
        return None, "ERR NUMBER"
    if value < low or value > high:
        return None, "ERR RANGE"
    return value, None


class OperationEngine:
    """Apply validated mutations and return canonical output lines."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        if len(args) != 5:
            return "ERR SYNTAX"
        pet_id, species_raw, power_raw, speed_raw, bond_raw = args
        if not valid_id(pet_id):
            return "ERR ID"
        species = species_code(species_raw)
        if species < 0:
            return "ERR SPECIES"
        power, err = decode(power_raw, 0, MAX_STAT)
        if err is not None:
            return err
        speed, err = decode(speed_raw, 0, MAX_STAT)
        if err is not None:
            return err
        bond, err = decode(bond_raw, 0, MAX_STAT)
        if err is not None:
            return err
        if self.registry.contains(pet_id):
            return "ERR DUPLICATE"
        if self.registry.count() >= REGISTRY_CAP:
            return "ERR RANGE"
        pet = build_pet(pet_id, species, power, speed, bond)
        self.journal.record(self.registry)
        self.registry.add(pet)
        return "OK REGISTER %s total=%d" % (pet_id, pet.total)

    def train(self, args):
        if len(args) != 3:
            return "ERR SYNTAX"
        pet_id, skill_raw, amount_raw = args
        if not valid_id(pet_id):
            return "ERR ID"
        skill = skill_code(skill_raw)
        if skill < 0:
            return "ERR SKILL"
        amount, err = decode(amount_raw, 1, MAX_TRAIN)
        if err is not None:
            return err
        pet = self.registry.get(pet_id)
        if pet is None:
            return "ERR NOT_FOUND"
        old = pet.skill_value(skill)
        new = clamp_stat(old + amount)
        self.journal.record(self.registry)
        updated = pet.with_skill(skill, new)
        self.registry.replace(updated)
        suffix = " MILESTONE" if old < MILESTONE <= new else ""
        return "OK TRAIN %s %s=%d%s" % (pet_id, skill_name(skill), new, suffix)

    def remove(self, args):
        if len(args) != 1:
            return "ERR SYNTAX"
        pet_id = args[0]
        if not valid_id(pet_id):
            return "ERR ID"
        if not self.registry.contains(pet_id):
            return "ERR NOT_FOUND"
        self.journal.record(self.registry)
        self.registry.remove(pet_id)
        return "OK REMOVE %s" % pet_id

    def rollback(self, args):
        if len(args) != 1:
            return "ERR SYNTAX"
        steps, err = decode(args[0], 1, 512)
        if err is not None:
            return err
        if not self.journal.can_rollback(steps):
            return "ERR NO_HISTORY"
        self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK %d count=%d" % (steps, self.registry.count())
