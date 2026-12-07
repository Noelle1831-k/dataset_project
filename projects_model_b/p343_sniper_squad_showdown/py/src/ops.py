"""Stateful domain operations and transition policy."""

from domain import (
    engagement_is_hit,
    compute_points,
    STATUS_DEPLOYED,
    STATUS_READY,
)


class OperationEngine:
    """Applies validated transitions onto a shared registry."""

    def __init__(self, registry):
        self.registry = registry

    def enlist(self, operative):
        """Insert a new operative, reporting DUP_ID on collisions."""
        if not self.registry.insert(operative):
            return ("ERR", "DUP_ID")
        return ("OK", "ENLIST", operative.oid)

    def reload(self, operative, updates):
        """Apply a loadout patch while the operative is still READY."""
        if operative is None:
            return ("ERR", "NOT_FOUND")
        if not operative.is_ready():
            return ("ERR", "LOCKED")
        if "rifle" in updates:
            operative.rifle = updates["rifle"]
        if "skill" in updates:
            operative.skill = updates["skill"]
        if "stealth" in updates:
            operative.stealth = updates["stealth"]
        if "range" in updates:
            operative.range = updates["range"]
        return ("OK", "LOADOUT", operative.oid)

    def engage(self, operative, distance):
        """Resolve one deterministic shot and update counters."""
        if operative is None:
            return ("ERR", "NOT_FOUND")
        if operative.is_kia():
            return ("ERR", "KIA")
        hit = engagement_is_hit(
            operative.skill, operative.stealth, operative.range, distance)
        points = 0
        operative.shots += 1
        if hit:
            points = compute_points(
                operative.skill, operative.range, operative.rifle)
            operative.hits += 1
            operative.score += points
        operative.status = STATUS_DEPLOYED
        return ("OK", "ENGAGE", operative.oid, 1 if hit else 0,
                points, operative.score)

    def standdown(self, operative):
        """Return a deployed operative to the READY pool."""
        if operative is None:
            return ("ERR", "NOT_FOUND")
        if operative.status != STATUS_DEPLOYED:
            return ("ERR", "NOT_DEPLOYED")
        operative.status = STATUS_READY
        return ("OK", "STANDDOWN", operative.oid,
                operative.shots, operative.hits)
