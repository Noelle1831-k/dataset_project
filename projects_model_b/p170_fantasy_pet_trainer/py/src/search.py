"""Predicate filtering, deterministic ordering, and top-K leaderboards."""

from domain import SKILL_NAMES
from lexer import parse_int, species_code

OPS = ("eq", "ge", "le", "gt", "lt")
STAT_INDEX = {"power": 0, "speed": 1, "bond": 2, "total": 3}


def stat_value(pet, stat):
    if stat == 0:
        return pet.power
    if stat == 1:
        return pet.speed
    if stat == 2:
        return pet.bond
    return pet.total


def matches(value, op, threshold):
    if op == "eq":
        return value == threshold
    if op == "ge":
        return value >= threshold
    if op == "le":
        return value <= threshold
    if op == "gt":
        return value > threshold
    return value < threshold


def ranked(pets):
    """Primary total descending, secondary pet id ascending."""
    return sorted(pets, key=lambda pet: (-pet.total, pet.pet_id))


def apply_filter(registry, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    species_raw, stat_raw, op, value_raw = args
    species = -1 if species_raw.lower() == "all" else species_code(species_raw)
    if species_raw.lower() != "all" and species < 0:
        return "ERR SPECIES"
    stat = STAT_INDEX.get(stat_raw.lower())
    if stat is None or op.lower() not in OPS:
        return "ERR RANGE"
    ok, value = parse_int(value_raw)
    if not ok:
        return "ERR NUMBER"
    if value < 0 or value > 30000:
        return "ERR RANGE"
    chosen = []
    for pet in registry.all_pets():
        if species >= 0 and pet.species != species:
            continue
        if matches(stat_value(pet, stat), op.lower(), value):
            chosen.append(pet)
    chosen = ranked(chosen)
    names = ",".join(pet.pet_id for pet in chosen) if chosen else "-"
    return "OK FILTER count=%d ids=%s" % (len(chosen), names)


def leaderboard(registry, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    ok, limit = parse_int(args[0])
    if not ok:
        return "ERR NUMBER"
    if limit < 1 or limit > 1000:
        return "ERR RANGE"
    chosen = ranked(registry.all_pets())[:limit]
    entries = ",".join("%s:%d" % (pet.pet_id, pet.total) for pet in chosen)
    if not entries:
        entries = "-"
    return "OK LEADERBOARD count=%d entries=%s" % (len(chosen), entries)
