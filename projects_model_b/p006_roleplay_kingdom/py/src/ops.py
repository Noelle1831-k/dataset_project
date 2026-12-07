"""Stateful kingdom policies for registration, building, actions and ticks."""
from domain import (BUILD_COST, BUILD_TYPES, MAX_POP, MAX_RESOURCE, STANCES,
                     build_kingdom, clamp)
from lexer import LexError, expect_keys, parse_uint, valid_atom


class OperationEngine:
    """Applies validated mutations and captures pre-change journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.turns = 0

    @staticmethod
    def _fail(code):
        return False, code, []

    def _capture(self):
        self.journal.capture(self.registry, self.turns)

    def register(self, params):
        """Create a kingdom from exact integer starting resources."""
        expect_keys(params, ("id", "name", "gold", "food", "troops", "pop"))
        kid = params["id"]
        name = params["name"]
        if not valid_atom(kid, 16) or not valid_atom(name, 20):
            return self._fail("BAD_ARG")
        try:
            gold = parse_uint(params["gold"])
            food = parse_uint(params["food"])
            troops = parse_uint(params["troops"])
            pop = parse_uint(params["pop"])
        except LexError as exc:
            return self._fail(exc.code)
        if any(v > MAX_RESOURCE for v in (gold, food, troops)) or not 1 <= pop <= MAX_POP:
            return self._fail("BAD_ARG")
        if self.registry.get(kid) is not None:
            return self._fail("DUPLICATE")
        if len(self.registry.all()) >= self.registry.capacity:
            return self._fail("LIMIT")
        kingdom = build_kingdom(kid, name, gold, food, troops, pop)
        self._capture()
        self.registry.add(kingdom)
        return True, "", [f"OK REGISTER id={kid}"]

    def build(self, params):
        """Spend resources to add one structure and improve stability."""
        expect_keys(params, ("id", "type"))
        kid = params["id"]
        kind = params["type"]
        kingdom = self.registry.get(kid)
        if kingdom is None:
            return self._fail("NOT_FOUND")
        if kind not in BUILD_TYPES:
            return self._fail("BAD_ARG")
        gold_cost, food_cost = BUILD_COST[kind]
        if kingdom.gold < gold_cost or kingdom.food < food_cost:
            return self._fail("INSUFFICIENT")
        self._capture()
        kingdom.gold -= gold_cost
        kingdom.food -= food_cost
        setattr(kingdom, kind, getattr(kingdom, kind) + 1)
        kingdom.stability = clamp(kingdom.stability + 2, 0, 100)
        return True, "", [f"OK BUILD id={kid} type={kind}"]

    def act(self, params):
        """Run one deterministic harvest, train, trade or patrol action."""
        expect_keys(params, ("id", "action", "amount"))
        kid = params["id"]
        action = params["action"]
        kingdom = self.registry.get(kid)
        if kingdom is None:
            return self._fail("NOT_FOUND")
        if action not in ("harvest", "train", "trade", "patrol"):
            return self._fail("BAD_ARG")
        try:
            amount = parse_uint(params["amount"])
        except LexError as exc:
            return self._fail(exc.code)
        if not 1 <= amount <= 500:
            return self._fail("BAD_ARG")
        if action == "train" and (kingdom.gold < amount * 2 or kingdom.food < amount):
            return self._fail("INSUFFICIENT")
        if action == "trade" and kingdom.food < amount * 2:
            return self._fail("INSUFFICIENT")
        if action == "patrol" and kingdom.food < amount:
            return self._fail("INSUFFICIENT")
        self._capture()
        if action == "harvest":
            kingdom.food = clamp(kingdom.food + amount * (1 + kingdom.farm // 2), 0, MAX_RESOURCE)
        elif action == "train":
            kingdom.gold -= amount * 2
            kingdom.food -= amount
            kingdom.troops = clamp(kingdom.troops + amount, 0, MAX_RESOURCE)
        elif action == "trade":
            kingdom.food -= amount * 2
            kingdom.gold = clamp(kingdom.gold + amount + kingdom.market * 2, 0, MAX_RESOURCE)
        else:
            kingdom.food -= amount
            kingdom.stability = clamp(kingdom.stability + amount // 10 + 1, 0, 100)
        return True, "", [f"OK ACT id={kid} action={action} amount={amount}"]

    def step(self, params):
        """Advance the economy for a bounded number of deterministic ticks."""
        expect_keys(params, ("ticks",))
        try:
            ticks = parse_uint(params["ticks"])
        except LexError as exc:
            return self._fail(exc.code)
        if not 1 <= ticks <= 50:
            return self._fail("BAD_ARG")
        self._capture()
        for _ in range(ticks):
            for k in self.registry.all():
                k.gold = clamp(k.gold + k.market * 4 + k.pop // 25, 0, MAX_RESOURCE)
                k.food = clamp(k.food + k.farm * 3 + k.pop // 40, 0, MAX_RESOURCE)
                upkeep = k.troops // 5 + k.pop // 50
                if k.food >= upkeep:
                    k.food -= upkeep
                else:
                    k.food = 0
                    k.stability = clamp(k.stability - 2, 0, 100)
                k.pop = clamp(k.pop + k.pop // 50 + k.farm // 2, 1, MAX_POP)
                _, wars = self.registry.relation_counts(k.kid)
                if wars:
                    k.stability = clamp(k.stability - wars, 0, 100)
                else:
                    k.stability = clamp(k.stability + 1, 0, 100)
        self.turns += ticks
        return True, "", [f"OK STEP ticks={ticks}"]

    def diplomacy(self, params):
        """Set a symmetric alliance, neutrality or war relation."""
        expect_keys(params, ("a", "b", "stance"))
        left = params["a"]
        right = params["b"]
        stance = params["stance"]
        if left == right:
            return self._fail("BAD_ARG")
        if self.registry.get(left) is None or self.registry.get(right) is None:
            return self._fail("NOT_FOUND")
        if stance not in STANCES:
            return self._fail("BAD_ARG")
        self._capture()
        self.registry.relation_set(left, right, stance)
        if stance == "war":
            for kid in (left, right):
                self.registry.get(kid).stability = clamp(self.registry.get(kid).stability - 5, 0, 100)
        elif stance == "ally":
            for kid in (left, right):
                self.registry.get(kid).stability = clamp(self.registry.get(kid).stability + 3, 0, 100)
        return True, "", [f"OK DIPLOMACY a={left} b={right} stance={stance}"]

    def rollback(self, params):
        """Restore a journal prefix and return its recorded turn count."""
        expect_keys(params, ("steps",))
        try:
            steps = parse_uint(params["steps"])
        except LexError as exc:
            return self._fail(exc.code)
        if not 1 <= steps <= 32:
            return self._fail("BAD_ARG")
        ok, code, turns = self.journal.rollback(steps, self.registry)
        if not ok:
            return self._fail(code)
        self.turns = turns
        return True, "", [f"OK ROLLBACK steps={steps}"]
