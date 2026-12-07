"""Stateful runner operations, policy guards and threshold rules."""
from domain import (
    CLASS_PROFILE,
    HEALTH_CAP,
    SUPPLY_CAP,
    build_runner,
    is_active,
    refresh_runner,
)


class OperationEngine:
    """Mutating commands; every success is journaled before state changes."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def deploy(self, rid, archetype, pace, health):
        """Register a survivor, rejecting duplicate ids."""
        if self.registry.get(rid) is not None:
            return "DUPLICATE_ID", None
        self.journal.record("DEPLOY", self.registry.snapshot())
        runner = self.registry.add(build_runner(rid, archetype, pace, health))
        line = "DEPLOY runner={} class={} pace={} health={} score={}".format(
            runner.rid, runner.archetype, runner.pace, runner.health, runner.score)
        return None, [line]

    def tick(self, n):
        """Advance the world n ticks, moving every ACTIVE runner in order."""
        self.journal.record("TICK", self.registry.snapshot())
        for _ in range(n):
            self.registry.tick += 1
            for runner in self.registry.all():
                if not is_active(runner):
                    continue
                self._advance(runner, self.registry.tick)
        counts = self.registry.status_counts()
        line = "TICK tick={} active={} downed={} extracted={}".format(
            self.registry.tick, counts["ACTIVE"], counts["DOWNED"], counts["EXTRACTED"])
        return None, [line]

    def _advance(self, runner, tick_no):
        """One runner step: stamina, distance gain, hazard pressure and perks."""
        profile = CLASS_PROFILE[runner.archetype]
        cost = 1 + (1 if runner.pace >= 7 else 0)
        if runner.stamina > 0:
            runner.stamina = max(0, runner.stamina - cost)
        gain = runner.pace + profile["pace"]
        if runner.stamina <= 0:
            gain = gain // 2
        runner.distance += gain
        evade = profile["evade"] + (1 if runner.stamina > 0 else 0)
        pressure = runner.distance // 60 + tick_no // 3 + 1
        if pressure > evade:
            runner.health -= (pressure - evade) * 2
        if runner.archetype == "MEDIC" and tick_no % 5 == 0 and runner.health < HEALTH_CAP:
            runner.health = min(HEALTH_CAP, runner.health + 3)
        if runner.archetype == "SCAV" and tick_no % 3 == 0:
            runner.supplies = min(SUPPLY_CAP, runner.supplies + 2)
        if tick_no % 4 == 0:
            runner.supplies = min(SUPPLY_CAP, runner.supplies + 1)
        refresh_runner(runner)

    def restock(self, rid, units):
        """Add supplies under the cap; downed survivors cannot be resupplied."""
        runner = self.registry.get(rid)
        if runner is None:
            return "NOT_FOUND", None
        if not is_active(runner):
            return "NOT_ACTIVE", None
        self.journal.record("RESTOCK", self.registry.snapshot())
        runner.supplies = min(SUPPLY_CAP, runner.supplies + units)
        refresh_runner(runner)
        line = "RESTOCK runner={} supplies={} score={}".format(
            runner.rid, runner.supplies, runner.score)
        return None, [line]

    def engage(self, rid, zombies):
        """Fight a zombie pack; each fight consumes one supply unit."""
        runner = self.registry.get(rid)
        if runner is None:
            return "NOT_FOUND", None
        if not is_active(runner):
            return "NOT_ACTIVE", None
        if runner.supplies < 1:
            return "NO_SUPPLIES", None
        self.journal.record("ENGAGE", self.registry.snapshot())
        runner.supplies -= 1
        profile = CLASS_PROFILE[runner.archetype]
        attack = 4 + profile["weapon"] + runner.pace + runner.stamina // 6
        killed = min(zombies, attack)
        damage = (zombies - killed) * 3
        runner.kills += killed
        runner.health -= damage
        refresh_runner(runner)
        line = "ENGAGE runner={} kills={} damage={} health={} status={} score={}".format(
            runner.rid, killed, damage, runner.health, runner.status, runner.score)
        return None, [line]

    def rollback(self, steps):
        """Restore the state captured before the n-th most recent mutation."""
        if not self.journal.can_rollback(steps):
            return "ROLLBACK_RANGE", None
        state, _labels = self.journal.rollback(steps)
        self.registry.restore(state)
        line = "ROLLBACK steps={} tick={} runners={}".format(
            steps, self.registry.tick, self.registry.count())
        return None, [line]
