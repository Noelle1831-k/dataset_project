"""Stateful city operations with policy checks and tick transitions."""

from domain import (MAX_BUILDINGS, MAX_LEVEL, KIND_PROFILES, make_building,
                    move_happiness, move_population, target_population,
                    happiness_target)
from lexer import LexError, parse_ident, parse_int


class OperationEngine:
    """Apply validated city mutations while recording pre-change snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def require_active(self):
        if not self.registry.active():
            raise LexError("STATE")

    def initialize(self, fields):
        budget = parse_int(fields, "budget", 1000, 0, 1000000)
        self.registry.reset(budget)
        self.journal.clear()
        return ("OK INIT treasury={} tick=0 buildings=0".format(budget))

    def build(self, fields):
        self.require_active()
        ident = parse_ident(fields, "id")
        kind = parse_ident(fields, "kind")
        district = parse_ident(fields, "district")
        if len(self.registry.state["buildings"]) >= MAX_BUILDINGS:
            raise LexError("LIMIT")
        if self.registry.get(ident) is not None:
            raise LexError("EXISTS")
        building = make_building(ident, kind, district)
        cost = KIND_PROFILES[building.kind]["cost"]
        if self.registry.state["treasury"] < cost:
            raise LexError("FUNDS")
        self.journal.record(self.registry.snapshot(), "BUILD")
        self.registry.state["treasury"] -= cost
        self.registry.add(building)
        return ("OK BUILD id={} kind={} district={} level=1 cost={} treasury={}"
                .format(ident, building.kind, building.district, cost,
                        self.registry.state["treasury"]))

    def upgrade(self, fields):
        self.require_active()
        ident = parse_ident(fields, "id")
        building = self.registry.get(ident)
        if building is None:
            raise LexError("NOT_FOUND")
        if building.level >= MAX_LEVEL:
            raise LexError("LIMIT")
        cost = KIND_PROFILES[building.kind]["upgrade"] * building.level
        if self.registry.state["treasury"] < cost:
            raise LexError("FUNDS")
        self.journal.record(self.registry.snapshot(), "UPGRADE")
        self.registry.state["treasury"] -= cost
        building.level += 1
        return ("OK UPGRADE id={} level={} cost={} treasury={}"
                .format(ident, building.level, cost,
                        self.registry.state["treasury"]))

    def demolish(self, fields):
        self.require_active()
        ident = parse_ident(fields, "id")
        building = self.registry.get(ident)
        if building is None:
            raise LexError("NOT_FOUND")
        refund = KIND_PROFILES[building.kind]["cost"] * building.level // 4
        self.journal.record(self.registry.snapshot(), "DEMOLISH")
        self.registry.remove(ident)
        self.registry.state["treasury"] += refund
        return ("OK DEMOLISH id={} refund={} treasury={} buildings={}"
                .format(ident, refund, self.registry.state["treasury"],
                        self.registry.count()))

    def step(self, fields):
        self.require_active()
        ticks = parse_int(fields, "n", 1, 1, 20)
        self.journal.record(self.registry.snapshot(), "STEP")
        revenue = 0
        upkeep = 0
        for _ in range(ticks):
            totals = self.registry.totals()
            revenue = totals["tax"]
            upkeep = totals["upkeep"]
            state = self.registry.state
            state["treasury"] += revenue - upkeep
            target = target_population(totals["capacity"], totals["jobs"])
            state["population"] = move_population(state["population"], target)
            goal = happiness_target(state["population"], totals["capacity"],
                                    totals["jobs"])
            state["happiness"] = move_happiness(state["happiness"], goal)
            state["tick"] += 1
        return ("OK STEP ticks={} tick={} treasury={} population={} happiness={}"
                " revenue={} upkeep={}".format(
                    ticks, self.registry.state["tick"],
                    self.registry.state["treasury"], self.registry.state["population"],
                    self.registry.state["happiness"], revenue, upkeep))

    def rollback(self, fields):
        self.require_active()
        count = parse_int(fields, "n", 1, 1, 10)
        if not self.journal.can_rollback(count):
            raise LexError("EMPTY")
        for _ in range(count):
            snap = self.journal.pop_last()
            self.registry.restore(snap)
        return ("OK ROLLBACK steps={} tick={} treasury={} buildings={}"
                .format(count, self.registry.state["tick"],
                        self.registry.state["treasury"], self.registry.count()))
