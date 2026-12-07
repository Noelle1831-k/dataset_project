"""Stateful building operations and simulation policy rules."""

import domain
import lexer
from registry import BuildingRegistry
from journal import JournalLog


class OperationEngine:
    """Own town resources, building mutations, ticks, and rollback."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry or BuildingRegistry()
        self.journal = journal or JournalLog()
        self.state = {}

    def reset(self, pairs):
        """Reset town values and clear both indexes and history."""
        gold = self._optional_int(pairs, "gold", domain.DEFAULT_STATE[0], 0, 1000000)
        mana = self._optional_int(pairs, "mana", domain.DEFAULT_STATE[1], 0, 1000000)
        wood = self._optional_int(pairs, "wood", domain.DEFAULT_STATE[2], 0, 1000000)
        pop = self._optional_int(pairs, "pop", domain.DEFAULT_STATE[3], 0, 100000)
        happy = self._optional_int(pairs, "happy", domain.DEFAULT_STATE[4], 0, 10000)
        for value in (gold, mana, wood, pop, happy):
            if value is None:
                return ["ERR BAD_VALUE"]
        self.state = {"tick": 0, "gold": gold, "mana": mana, "wood": wood,
                      "population": pop, "happiness": happy}
        self.registry.reset()
        self.journal.clear()
        return [self._state_line("INIT")]

    def build(self, pairs):
        """Construct a building after identity, space, and cost checks."""
        identifier = lexer.decode_id(pairs.get("id"))
        kind = lexer.decode_type(pairs.get("type"))
        x_coord = lexer.decode_int(pairs.get("x"))
        y_coord = lexer.decode_int(pairs.get("y"))
        tier = self._optional_int(pairs, "tier", 1, 1, domain.MAX_TIER)
        if identifier is None or kind is None:
            return ["ERR BAD_VALUE"]
        if x_coord is None or y_coord is None or tier is None:
            return ["ERR BAD_VALUE"]
        if not (0 <= x_coord < domain.GRID_LIMIT and 0 <= y_coord < domain.GRID_LIMIT):
            return ["ERR OUT_OF_BOUNDS"]
        if self.registry.find(identifier) is not None:
            return ["ERR DUPLICATE id=" + identifier]
        if self.registry.occupied(x_coord, y_coord):
            return ["ERR OCCUPIED"]
        cost = domain.build_cost(kind, tier)
        if not self._affordable(cost):
            return [self._shortage(cost)]
        self.journal.capture("BUILD", self.state, self.registry.items())
        self.state["gold"] -= cost[0]
        self.state["mana"] -= cost[1]
        self.state["wood"] -= cost[2]
        item = domain.make_building(identifier, kind, tier, x_coord, y_coord,
                                    self.state["tick"], cost[0], cost[1], cost[2])
        self.registry.add(item)
        return ["BUILD id=%s type=%s tier=%d x=%d y=%d cost_gold=%d cost_mana=%d cost_wood=%d"
                % (identifier, kind, tier, x_coord, y_coord, cost[0], cost[1], cost[2])]

    def upgrade(self, pairs):
        """Advance an existing building exactly one tier."""
        identifier = lexer.decode_id(pairs.get("id"))
        item = self.registry.find(identifier) if identifier else None
        if identifier is None:
            return ["ERR BAD_VALUE"]
        if item is None:
            return ["ERR NOT_FOUND id=" + identifier]
        if item["tier"] >= domain.MAX_TIER:
            return ["ERR MAX_TIER id=" + identifier]
        cost = domain.upgrade_cost(item["type"], item["tier"] + 1)
        if not self._affordable(cost):
            return [self._shortage(cost)]
        self.journal.capture("UPGRADE", self.state, self.registry.items())
        self.state["gold"] -= cost[0]
        self.state["mana"] -= cost[1]
        self.state["wood"] -= cost[2]
        item["tier"] += 1
        item["invested_gold"] += cost[0]
        item["invested_mana"] += cost[1]
        item["invested_wood"] += cost[2]
        return ["UPGRADE id=%s tier=%d cost_gold=%d cost_mana=%d cost_wood=%d"
                % (identifier, item["tier"], cost[0], cost[1], cost[2])]

    def demolish(self, pairs):
        """Remove a building and return one quarter of its investment."""
        identifier = lexer.decode_id(pairs.get("id"))
        item = self.registry.find(identifier) if identifier else None
        if identifier is None:
            return ["ERR BAD_VALUE"]
        if item is None:
            return ["ERR NOT_FOUND id=" + identifier]
        refund = (item["invested_gold"] * 25 // 100,
                  item["invested_mana"] * 25 // 100,
                  item["invested_wood"] * 25 // 100)
        self.journal.capture("DEMOLISH", self.state, self.registry.items())
        self.registry.remove(identifier)
        self.state["gold"] += refund[0]
        self.state["mana"] += refund[1]
        self.state["wood"] += refund[2]
        return ["DEMOLISH id=%s refund_gold=%d refund_mana=%d refund_wood=%d"
                % (identifier, refund[0], refund[1], refund[2])]

    def step(self, pairs):
        """Advance one to twenty deterministic town ticks."""
        steps = lexer.decode_int(pairs.get("n"))
        if steps is None or not 1 <= steps <= 20:
            return ["ERR BAD_VALUE"]
        self.journal.capture("STEP", self.state, self.registry.items())
        for _ in range(steps):
            self._tick_once()
        return [self._state_line("STEP n=%d" % steps)]

    def undo(self, pairs):
        """Roll the town back by a requested number of snapshots."""
        steps = lexer.decode_int(pairs.get("n"))
        if steps is None or not 1 <= steps <= 20:
            return ["ERR BAD_VALUE"]
        snapshot = self.journal.undo(steps)
        if snapshot is None:
            return ["ERR UNDO_EMPTY"]
        self.state = snapshot["state"]
        self.registry.reset(snapshot["buildings"])
        return [self._state_line("UNDO n=%d" % steps)]

    def _tick_once(self):
        gold_prod = mana_prod = wood_prod = joy = 0
        gold_upkeep = mana_upkeep = 0
        for item in self.registry.items():
            rates = domain.production_rates(item)
            upkeep = domain.building_upkeep(item)
            gold_prod += rates[0]
            mana_prod += rates[1]
            wood_prod += rates[2]
            joy += rates[3]
            gold_upkeep += upkeep[0]
            mana_upkeep += upkeep[1]
        self.state["gold"] += gold_prod
        self.state["mana"] += mana_prod
        self.state["wood"] += wood_prod
        shortages = 0
        if self.state["gold"] < gold_upkeep:
            self.state["gold"] = 0
            shortages += 1
        else:
            self.state["gold"] -= gold_upkeep
        if self.state["mana"] < mana_upkeep:
            self.state["mana"] = 0
            shortages += 1
        else:
            self.state["mana"] -= mana_upkeep
        capacity = domain.population_capacity(self.registry.items())
        overcrowded = max(0, self.state["population"] - capacity)
        joy -= shortages * 120 + overcrowded * 40
        self.state["happiness"] = min(10000, max(0, self.state["happiness"] + joy))
        if shortages:
            self.state["population"] = max(0, self.state["population"] - 1)
        elif self.state["happiness"] >= 4000 and self.state["population"] < capacity:
            growth = 1 + self.registry.count() // 4
            self.state["population"] = min(capacity, self.state["population"] + growth)
        self.state["tick"] += 1

    def _optional_int(self, pairs, name, default, low, high):
        if name not in pairs:
            return default
        value = lexer.decode_int(pairs[name])
        if value is None or not low <= value <= high:
            return None
        return value

    def _affordable(self, cost):
        return (self.state["gold"] >= cost[0] and self.state["mana"] >= cost[1]
                and self.state["wood"] >= cost[2])

    def _shortage(self, cost):
        return ("ERR INSUFFICIENT need_gold=%d need_mana=%d need_wood=%d"
                % (cost[0], cost[1], cost[2]))

    def _state_line(self, prefix):
        return ("%s tick=%d buildings=%d gold=%d mana=%d wood=%d pop=%d happy=%d"
                % (prefix, self.state["tick"], self.registry.count(), self.state["gold"],
                   self.state["mana"], self.state["wood"],
                   self.state["population"], self.state["happiness"]))
