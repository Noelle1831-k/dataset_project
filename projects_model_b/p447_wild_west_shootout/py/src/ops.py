"""Transactional shootout operations, weapon policy, and deterministic hits."""

from domain import (AMMO_MAX, BOUNTY_MAX, DEFENSE, DomainError, HP_MAX,
                    STATUS_DOWN, build_combatant, read_int, read_text,
                    validate_role, validate_weapon)
from journal import JournalLog
from lexer import parse_int
from registry import Registry

WEAPON_BASE = {"revolver": 18, "shotgun": 30, "rifle": 24}
DIST_MOD = {"near": 4, "mid": 0, "far": -4}
CHANCE_MOD = {"near": 0, "mid": -1200, "far": -2400}


def checksum(text):
    """Return a platform-independent 32-bit FNV-1a checksum."""
    value = 2166136261
    for byte in text.encode("utf-8"):
        value ^= byte
        value = (value * 16777619) & 0xFFFFFFFF
    return value


def hit_chance(attacker, target, weapon, distance):
    """Compute integer basis-point accuracy for one shot."""
    weapon_mod = {"revolver": 400, "shotgun": 900, "rifle": 1000}[weapon]
    if weapon == "shotgun":
        weapon_mod += {"near": 900, "mid": 0, "far": -900}[distance]
    defense_mod = DEFENSE[target.role] * 50
    chance = attacker.acc + CHANCE_MOD[distance] + weapon_mod - defense_mod
    return max(0, min(10000, chance))


def shot_damage(attacker, target, weapon, distance):
    """Compute minimum-one integer damage for a successful shot."""
    raw = WEAPON_BASE[weapon] + DIST_MOD[distance] - DEFENSE[target.role]
    raw += min(6, attacker.kills)
    return max(1, raw)


class OperationEngine:
    """Applies state transitions while journaling pre-change snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a combatant and return its identifier and score."""
        entity = build_combatant(args)
        if self.registry.get(entity.ident) is not None:
            raise DomainError("DUP")
        self.journal.record("REGISTER", self.registry.snapshot())
        self.registry.add(entity)
        return entity

    def engage(self, args):
        """Resolve a deterministic volley and return a compact result record."""
        attacker = self.registry.require(read_text(args, "id"))
        target = self.registry.require(read_text(args, "target"))
        if attacker.ident == target.ident:
            raise DomainError("SELF")
        if attacker.status == STATUS_DOWN:
            raise DomainError("DOWN")
        if target.status == STATUS_DOWN:
            raise DomainError("DOWN")
        weapon = validate_weapon(read_text(args, "weapon"))
        distance = read_text(args, "distance").lower()
        if distance not in CHANCE_MOD:
            raise DomainError("ARG")
        shots = parse_int(read_text(args, "shots"), 1, 6)
        if attacker.ammo < shots:
            raise DomainError("AMMO")
        self.journal.record("ENGAGE", self.registry.snapshot())
        attacker.ammo -= shots
        chance = hit_chance(attacker, target, weapon, distance)
        hits = 0
        damage = 0
        for index in range(shots):
            roll = checksum(
                attacker.ident + "|" + target.ident + "|" + str(index)
                + "|" + str(attacker.ammo)
            ) % 10000
            if roll < chance:
                dealt = shot_damage(attacker, target, weapon, distance)
                target.hp = max(0, target.hp - dealt)
                hits += 1
                damage += dealt
        if target.hp == 0 and target.status == "up":
            target.status = STATUS_DOWN
            attacker.kills += 1
            attacker.bounty += target.bounty
        return attacker, target, hits, damage, shots

    def update(self, args):
        """Mutate exactly one supported field on a live combatant."""
        entity = self.registry.require(read_text(args, "id"))
        if entity.status == STATUS_DOWN:
            raise DomainError("DOWN")
        field = read_text(args, "field").lower()
        raw = read_text(args, "value")
        if field == "hp":
            value = parse_int(raw, 1, HP_MAX)
        elif field == "ammo":
            value = parse_int(raw, 0, AMMO_MAX)
        elif field == "acc":
            value = parse_int(raw, 0, 10000)
        elif field == "bounty":
            value = parse_int(raw, 0, BOUNTY_MAX)
        elif field == "weapon":
            value = validate_weapon(raw)
        elif field == "role":
            value = validate_role(raw)
        else:
            raise DomainError("ARG")
        self.journal.record("UPDATE", self.registry.snapshot())
        setattr(entity, field, value)
        return entity, field, value

    def remove(self, args):
        """Remove a combatant after recording a reversible snapshot."""
        ident = read_text(args, "id")
        self.registry.require(ident)
        self.journal.record("REMOVE", self.registry.snapshot())
        return self.registry.remove(ident)

    def rollback(self, steps):
        """Restore history and report the post-rollback journal depth."""
        return self.journal.rollback(steps, self.registry)


def build_engine():
    """Construct the standard registry/operation/journal service graph."""
    registry = Registry()
    return OperationEngine(registry, JournalLog(registry), )
