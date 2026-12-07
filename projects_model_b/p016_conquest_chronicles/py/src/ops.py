"""Stateful conquest operations and battle policy."""

from domain import (DomainError, GARRISON_MAX, build_province,
                    ensure_troops, terrain_multiplier)
from lexer import bounded_int


class OperationEngine:
    """Applies validated mutations against a registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a province from six decoded command arguments."""
        pid = bounded_int(args[0], 1, 99999)
        terrain = args[1]
        garrison = bounded_int(args[2], 0, 1000000)
        resource = bounded_int(args[3], 0, 1000000)
        tech = bounded_int(args[4], 0, 5000)
        owner = bounded_int(args[5], 0, 2)
        province = build_province(pid, terrain, garrison,
                                  resource, tech, owner)
        if pid in self.registry.items:
            raise DomainError("EXISTS")
        self.journal.record(self.registry)
        self.registry.add(province)
        return "OK REGISTER %d" % pid

    def muster(self, args):
        """Recruit troops at three resource units each."""
        pid = bounded_int(args[0], 1, 99999)
        troops = bounded_int(args[1], 1, 200000)
        province = self.registry.require(pid)
        if province.owner != 1:
            raise DomainError("STATE")
        ensure_troops(troops)
        cost = troops * 3
        if province.resource < cost:
            raise DomainError("RESOURCE")
        if province.garrison + troops > GARRISON_MAX:
            raise DomainError("RANGE")
        self.journal.record(self.registry)
        province.resource -= cost
        province.garrison += troops
        return "OK MUSTER %d %d" % (pid, province.garrison)

    def march(self, args):
        """Resolve a deterministic attack between two provinces."""
        source_id = bounded_int(args[0], 1, 99999)
        target_id = bounded_int(args[1], 1, 99999)
        troops = bounded_int(args[2], 1, 200000)
        if source_id == target_id:
            raise DomainError("STATE")
        source = self.registry.require(source_id)
        target = self.registry.require(target_id)
        if source.owner != 1 or target.owner == 1:
            raise DomainError("STATE")
        ensure_troops(troops)
        if source.garrison < troops:
            raise DomainError("FORCE")
        attack = troops * (10000 + source.tech) // 10000
        defence = (target.garrison
                   * terrain_multiplier(target.terrain) // 1000)
        self.journal.record(self.registry)
        source.garrison -= troops
        if attack > defence:
            target.owner = 1
            target.garrison = max(1, (attack - defence) // 2)
            target.tech = max(target.tech, source.tech // 2)
            return "OK CONQUER %d %d" % (target_id, target.garrison)
        removed = (attack * 1000
                   // terrain_multiplier(target.terrain)) // 2
        target.garrison = max(0, target.garrison - removed)
        return "OK REPEL %d %d" % (target_id, target.garrison)
