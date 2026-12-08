"""Stateful domain operations, policy rules and threshold triggers."""
from domain import (ASSETS, MAX_LEVEL, MAX_TROOPS, MIN_MARCH, asset_index,
                    build_kingdom, develop_cost, garrison_for, march_power,
                    recruit_cost)


class OperationError(Exception):
    """Carries a protocol error code such as FUNDS or NOT_FOUND."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Every accepted write is journaled before the entity is mutated."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def found(self, kid, house, gold, grain):
        if self.registry.has(kid):
            raise OperationError("DUP")
        kingdom = build_kingdom(kid, house, gold, grain)
        self.journal.capture(kid, None, "FOUND", self.registry.turn)
        self.registry.add(kingdom)
        self.registry.turn += 1
        return ["OK FOUND id=%s score=%d" % (kid, kingdom.score())]

    def develop(self, kid, asset):
        kingdom = self.registry.get(kid)
        if kingdom is None:
            raise OperationError("NOT_FOUND")
        try:
            slot = asset_index(asset)
        except ValueError:
            raise OperationError("NOT_FOUND")
        level = kingdom.assets[asset]
        if level >= MAX_LEVEL:
            raise OperationError("LIMIT")
        cost = develop_cost(level)
        if kingdom.gold < cost:
            raise OperationError("FUNDS")
        self.journal.capture(kid, kingdom.clone(), "DEVELOP", self.registry.turn)
        kingdom.gold -= cost
        kingdom.assets[ASSETS[slot]] = level + 1
        self.registry.turn += 1
        return ["OK DEVELOP id=%s asset=%s level=%d gold=%d"
                % (kid, ASSETS[slot], level + 1, kingdom.gold)]

    def recruit(self, kid, troops):
        kingdom = self.registry.get(kid)
        if kingdom is None:
            raise OperationError("NOT_FOUND")
        if kingdom.troops + troops > MAX_TROOPS:
            raise OperationError("LIMIT")
        gold_cost, grain_cost = recruit_cost(troops)
        if kingdom.gold < gold_cost or kingdom.grain < grain_cost:
            raise OperationError("FUNDS")
        self.journal.capture(kid, kingdom.clone(), "RECRUIT", self.registry.turn)
        kingdom.gold -= gold_cost
        kingdom.grain -= grain_cost
        kingdom.troops += troops
        self.registry.turn += 1
        return ["OK RECRUIT id=%s troops=%d gold=%d grain=%d"
                % (kid, kingdom.troops, kingdom.gold, kingdom.grain)]

    def march(self, kid, index, territory, sent):
        kingdom = self.registry.get(kid)
        if kingdom is None:
            raise OperationError("NOT_FOUND")
        if sent < MIN_MARCH:
            raise OperationError("RANGE")
        if kingdom.troops < sent:
            raise OperationError("LIMIT")
        self.journal.capture(kid, kingdom.clone(), "MARCH", self.registry.turn)
        power = march_power(sent, kingdom.assets["barracks"], kingdom.assets["wall"])
        garrison = garrison_for(index)
        victory = power > garrison
        casualties = sent // 4 if victory else sent // 2
        kingdom.troops -= casualties
        if victory:
            kingdom.held.add(territory)
            kingdom.gold += index * 10
            kingdom.grain += index * 5
        kingdom.status = "active" if kingdom.troops > 0 or kingdom.gold > 0 else "fallen"
        self.registry.turn += 1
        return ["OK MARCH id=%s target=%s result=%s casualties=%d troops=%d territories=%d"
                % (kid, territory, "VICTORY" if victory else "DEFEAT",
                   casualties, kingdom.troops, kingdom.holdings())]
