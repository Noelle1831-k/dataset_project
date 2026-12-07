"""Stateful economy, construction, recruitment, raid, and turn operations."""
from lexer import LexError, decode_uint
from domain import (BUILD_SPECS, MAX_RESOURCE, MAX_ARMY, MAX_BUILDINGS,
                    MAX_LEVEL, MAX_TURNS, valid_id, valid_type, raid_defense,
                    check_bounds)

class OperationEngine:
    """Applies validated commands to a registry and records undo points."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _mark(self, action):
        self.journal.record(self.registry.snapshot(), action)

    def init(self, tokens):
        gold = decode_uint(tokens, "gold", 0, MAX_RESOURCE)
        food = decode_uint(tokens, "food", 0, MAX_RESOURCE)
        army = decode_uint(tokens, "army", 0, MAX_ARMY)
        self.registry.reset(gold, food, army)
        self.journal.clear()
        return "OK INIT turn=0 gold=%d food=%d army=%d" % (gold, food, army)

    def build(self, tokens):
        if not self.registry.active:
            return "ERR STATE"
        build_id = tokens.get("id", "")
        kind = tokens.get("type", "")
        if not valid_id(build_id) or not valid_type(kind):
            return "ERR ARG"
        existing = self.registry.lookup(build_id)
        if existing is not None and existing["type"] != kind:
            return "ERR CONFLICT"
        if existing is not None and existing["level"] >= MAX_LEVEL:
            return "ERR LIMIT"
        if existing is None and self.registry.count() >= MAX_BUILDINGS:
            return "ERR LIMIT"
        spec = BUILD_SPECS[kind]
        factor = 1 if existing is None else existing["level"]
        gold_cost = spec["gold"] * factor
        food_cost = spec["food"] * factor
        if self.registry.gold < gold_cost or self.registry.food < food_cost:
            return "ERR RESOURCE"
        self._mark("BUILD")
        self.registry.gold -= gold_cost
        self.registry.food -= food_cost
        if existing is None:
            existing = self.registry.add(build_id, kind)
        else:
            existing["level"] += 1
        return "OK BUILD id=%s type=%s level=%d turn=%d gold=%d food=%d" % (
            build_id, kind, existing["level"], self.registry.turn,
            self.registry.gold, self.registry.food)

    def recruit(self, tokens):
        if not self.registry.active:
            return "ERR STATE"
        count = decode_uint(tokens, "n", 1, 2000)
        bonus = self.registry.barracks_count() * count // 10
        added = count + bonus
        gold_cost = count * 2
        if self.registry.gold < gold_cost or self.registry.food < count:
            return "ERR RESOURCE"
        if self.registry.army + added > MAX_ARMY:
            return "ERR LIMIT"
        self._mark("RECRUIT")
        self.registry.gold -= gold_cost
        self.registry.food -= count
        self.registry.army += added
        return "OK RECRUIT requested=%d added=%d army=%d gold=%d food=%d" % (
            count, added, self.registry.army, self.registry.gold, self.registry.food)

    def raid(self, tokens):
        if not self.registry.active:
            return "ERR STATE"
        target = tokens.get("target", "")
        if not valid_id(target) or len(target) > 12:
            return "ERR ARG"
        units = decode_uint(tokens, "units", 1, min(100000, self.registry.army))
        defense = raid_defense(target)
        power = units * 3 + self.registry.barracks_count() * 15
        self._mark("RAID")
        self.registry.raids += 1
        if power > defense:
            casualties = min(units, defense // 5)
            loot_gold = 50 + defense
            loot_food = 30 + defense // 2
            self.registry.army -= casualties
            self.registry.gold = min(MAX_RESOURCE, self.registry.gold + loot_gold)
            self.registry.food = min(MAX_RESOURCE, self.registry.food + loot_food)
            self.registry.wins += 1
            return ("OK RAID target=%s result=WIN power=%d defense=%d casualties=%d "
                    "loot_gold=%d loot_food=%d gold=%d food=%d army=%d") % (
                    target, power, defense, casualties, loot_gold, loot_food,
                    self.registry.gold, self.registry.food, self.registry.army)
        casualties = units // 2 + units % 2
        self.registry.army -= casualties
        self.registry.losses += 1
        return ("OK RAID target=%s result=LOSS power=%d defense=%d casualties=%d "
                "loot_gold=0 loot_food=0 gold=%d food=%d army=%d") % (
                target, power, defense, casualties, self.registry.gold,
                self.registry.food, self.registry.army)

    def step(self, tokens):
        if not self.registry.active:
            return "ERR STATE"
        turns = decode_uint(tokens, "turns", 1, MAX_TURNS)
        self._mark("STEP")
        food_yield = 0
        gold_yield = 0
        for item in self.registry.buildings.values():
            spec = BUILD_SPECS[item["type"]]
            food_yield += spec["food_yield"] * item["level"]
            gold_yield += spec["gold_yield"] * item["level"]
        total_food = 0
        total_gold = 0
        total_upkeep = 0
        alerts = 0
        for _ in range(turns):
            self.registry.turn += 1
            self.registry.food = min(MAX_RESOURCE, self.registry.food + food_yield)
            self.registry.gold = min(MAX_RESOURCE, self.registry.gold + gold_yield)
            total_food += food_yield
            total_gold += gold_yield
            upkeep = self.registry.army // 20
            total_upkeep += upkeep
            if self.registry.food >= upkeep:
                self.registry.food -= upkeep
            else:
                self.registry.food = 0
                loss = max(1, self.registry.army // 10) if self.registry.army else 0
                self.registry.army = max(0, self.registry.army - loss)
                self.registry.alerts += 1
                alerts += 1
        return ("OK STEP turns=%d turn=%d gold=%d food=%d army=%d gold_gain=%d "
                "food_gain=%d upkeep=%d alerts=%d") % (
                turns, self.registry.turn, self.registry.gold, self.registry.food,
                self.registry.army, total_gold, total_food, total_upkeep, alerts)

    def rollback(self, tokens):
        if not self.registry.active:
            return "ERR STATE"
        steps = decode_uint(tokens, "n", 1, 32)
        snap = self.journal.take(steps)
        if snap is None:
            return "ERR EMPTY"
        self.registry.load(snap)
        return "OK ROLLBACK n=%d turn=%d gold=%d food=%d army=%d" % (
            steps, self.registry.turn, self.registry.gold, self.registry.food,
            self.registry.army)
