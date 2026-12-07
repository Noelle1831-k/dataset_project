"""Stateful colony operations, costs and deterministic tick simulation."""
import re

from domain import (BUILD_SPECS, MAX_LEVEL, PLANETS, ColonyState,
                    GameError)
from journal import Journal
from registry import Registry
from lexer import decode_int

_NAME_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,19}$")


class OperationEngine:
    """Applies mutating commands while preserving rollback snapshots."""

    def __init__(self):
        self.state = None
        self.registry = Registry()
        self.journal = Journal()

    def _require(self, args, allowed):
        for key in args:
            if key not in allowed:
                raise GameError("ARG", "key=" + key)

    def _ready(self):
        if self.state is None:
            raise GameError("STATE", "init_required")

    def _save(self):
        snap = {"state": self.state.snapshot(),
                "registry": self.registry.snapshot()}
        self.journal.push(snap)
        return snap

    def _load(self, snap):
        self.state.restore(snap["state"])
        self.registry.restore(snap["registry"])

    def init_colony(self, args):
        self._require(args, ("name", "planet"))
        if "name" not in args or "planet" not in args:
            raise GameError("ARG", "missing=name_planet")
        name = args["name"]
        planet = args["planet"].lower()
        if _NAME_RE.match(name) is None:
            raise GameError("ARG", "key=name")
        if planet not in PLANETS:
            raise GameError("ARG", "key=planet")
        self.state = ColonyState(name, planet)
        self.registry = Registry()
        self.journal = Journal()
        return ["OK INIT name=%s planet=%s turn=0" % (name, planet)]

    def build(self, args):
        self._require(args, ("kind",))
        self._ready()
        if "kind" not in args:
            raise GameError("ARG", "missing=kind")
        kind = args["kind"].lower()
        if kind not in BUILD_SPECS:
            raise GameError("ARG", "key=kind")
        count = self.registry.count_kind(kind)
        credits = BUILD_SPECS[kind]["credits"] * (count + 1)
        alloy = BUILD_SPECS[kind]["alloy"] * (count + 1)
        if self.state.credits < credits:
            raise GameError("RESOURCE", "credits")
        if self.state.alloy < alloy:
            raise GameError("RESOURCE", "alloy")
        self._save()
        item = self.registry.add(kind, 1)
        self.state.credits -= credits
        self.state.alloy -= alloy
        self.state.built += 1
        self.journal.record(self.state.turn, "BUILD", "id=" + item.label())
        return ["OK BUILD id=%s kind=%s level=1 credits=%d alloy=%d" %
                (item.label(), kind, self.state.credits, self.state.alloy)]

    def upgrade(self, args):
        self._require(args, ("id",))
        self._ready()
        if "id" not in args:
            raise GameError("ARG", "missing=id")
        item = self.registry.get(args["id"])
        if item is None:
            raise GameError("NOT_FOUND", "id=" + args["id"].upper())
        if item.level >= MAX_LEVEL:
            raise GameError("LIMIT", "level")
        credits = 90 + item.level * 70
        alloy = 20 + item.level * 15
        if self.state.credits < credits:
            raise GameError("RESOURCE", "credits")
        if self.state.alloy < alloy:
            raise GameError("RESOURCE", "alloy")
        self._save()
        item.level += 1
        self.state.credits -= credits
        self.state.alloy -= alloy
        self.state.upgraded += 1
        self.journal.record(self.state.turn, "UPGRADE", "id=" + item.label())
        return ["OK UPGRADE id=%s level=%d credits=%d alloy=%d" %
                (item.label(), item.level, self.state.credits, self.state.alloy)]

    def step(self, args):
        self._require(args, ("ticks",))
        self._ready()
        if "ticks" not in args:
            raise GameError("ARG", "missing=ticks")
        ticks = decode_int(args["ticks"], 1, 50)
        if ticks is None:
            raise GameError("BOUNDS", "key=ticks")
        self._save()
        for _ in range(ticks):
            self._one_tick()
        self.journal.record(self.state.turn, "STEP", "ticks=%d" % ticks)
        return ["OK STEP ticks=%d turn=%d credits=%d alloy=%d food=%d "
                "research=%d pop=%d morale=%d" %
                (ticks, self.state.turn, self.state.credits, self.state.alloy,
                 self.state.food, self.state.research, self.state.pop,
                 self.state.morale)]

    def _one_tick(self):
        credit_gain = 0
        alloy_gain = 0
        food_gain = 0
        research_gain = 0
        for item in self.registry.items:
            if item.kind == "solar":
                credit_gain += item.level + 4
            elif item.kind == "extractor":
                alloy_gain += 2 * item.level + 3
                food_gain += 1 + (1 if self.state.planet == "terra" else 0)
                if self.state.planet == "mars":
                    alloy_gain += 1
            elif item.kind == "lab":
                research_gain += item.level + 2
                if self.state.planet == "europa":
                    research_gain += 1
        need = (self.state.pop + 4) // 5
        upkeep = len(self.registry.items) * 2 + self.state.pop // 10
        capacity = self.registry.capacity()
        available_food = self.state.food + food_gain
        shortage = available_food < need
        self.state.credits = max(0, self.state.credits + credit_gain - upkeep)
        self.state.alloy += alloy_gain
        self.state.food = max(0, available_food - need)
        self.state.research += research_gain
        if shortage:
            self.state.morale -= 300
            self.state.shortages += 1
        else:
            self.state.morale += 50
        crowded = self.state.pop > capacity
        if crowded:
            self.state.morale -= 250
            self.state.overcrowded += 1
        self.state.morale = max(0, min(10000, self.state.morale))
        self.state.turn += 1
        if shortage or crowded or self.state.morale < 3000:
            self.state.alerts += 1
        if shortage and self.state.morale < 2000 and self.state.pop > 0:
            self.state.pop -= 1
        elif (capacity >= self.state.pop + 1 and self.state.food >= 20 and
              self.state.morale >= 5000 and self.state.turn % 3 == 0):
            self.state.pop += 1

    def rollback(self, args):
        self._require(args, ("steps",))
        self._ready()
        steps = 1
        if "steps" in args:
            steps = decode_int(args["steps"], 1, 100000)
            if steps is None:
                raise GameError("BOUNDS", "key=steps")
        snap = self.journal.rewind(steps)
        if snap is None:
            raise GameError("EMPTY", "history")
        self._load(snap)
        self.state.rollbacks += 1
        self.journal.record(self.state.turn, "ROLLBACK", "steps=%d" % steps)
        return ["OK ROLLBACK steps=%d turn=%d structures=%d" %
                (steps, self.state.turn, len(self.registry.items))]
