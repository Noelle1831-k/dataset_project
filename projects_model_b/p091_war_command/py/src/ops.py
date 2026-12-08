"""Stateful campaign commands, policy checks, and deterministic battle resolution."""
from domain import (build_unit, type_valid, battle_score, after_battle,
                    GARRISON, MARCHING, FORTIFIED)
from lexer import parse_int, require_keys, valid_id, valid_sector

ACTIONS = ("march", "fortify", "rally", "disband", "assault")


class OperationEngine:
    """Applies validated command arguments to world, registry, and journal."""

    def __init__(self, world, registry, journal):
        self.world = world
        self.registry = registry
        self.journal = journal

    def _fail(self, code):
        return False, [f"ERR {code}"]

    def _record(self):
        self.journal.record(self.world, self.registry)

    def init(self, parsed):
        if require_keys(parsed, ("supply", "capacity")):
            return self._fail("SYNTAX")
        supply, err = parse_int(parsed.args["supply"], 0, 1000000)
        if err:
            return self._fail(err)
        capacity, err = parse_int(parsed.args["capacity"], 1, 1000)
        if err:
            return self._fail(err)
        self.world.initialized = True
        self.world.supply = supply
        self.world.capacity = capacity
        self.world.tick = 0
        self.registry.clear()
        self.journal.clear()
        return True, [f"OK INIT supply={supply} capacity={capacity} units=0 tick=0"]

    def deploy(self, parsed):
        if not self.world.initialized:
            return self._fail("NO_INIT")
        keys = ("id", "type", "power", "upkeep", "sector")
        if require_keys(parsed, keys):
            return self._fail("SYNTAX")
        uid = parsed.args["id"]
        kind = parsed.args["type"].lower()
        sector = parsed.args["sector"]
        if not valid_id(uid) or not valid_sector(sector):
            return self._fail("BAD_ARG")
        if not type_valid(kind):
            return self._fail("UNKNOWN_TYPE")
        power, err = parse_int(parsed.args["power"], 1, 9999)
        if err:
            return self._fail(err)
        upkeep, err = parse_int(parsed.args["upkeep"], 0, 9999)
        if err:
            return self._fail(err)
        if self.registry.get(uid) is not None:
            return self._fail("DUPLICATE")
        if self.registry.count() + 1 > self.world.capacity:
            return self._fail("CAPACITY")
        if self.registry.total_upkeep() + upkeep > self.world.supply:
            return self._fail("SUPPLY")
        self._record()
        unit = build_unit(uid, kind, power, upkeep, sector)
        self.registry.add(unit)
        self.world.tick += 1
        left = self.world.supply - self.registry.total_upkeep()
        return True, [f"OK DEPLOY id={uid} type={kind} power={power} "
                      f"upkeep={upkeep} sector={sector} supply_left={left} tick={self.world.tick}"]

    def order(self, parsed):
        if not self.world.initialized:
            return self._fail("NO_INIT")
        if require_keys(parsed, ("id", "action"), ("sector", "target")):
            return self._fail("SYNTAX")
        uid = parsed.args["id"]
        action = parsed.args["action"].lower()
        if not valid_id(uid) or action not in ACTIONS:
            return self._fail("BAD_ARG")
        unit = self.registry.get(uid)
        if unit is None:
            return self._fail("NOT_FOUND")
        if action == "march":
            if "sector" not in parsed.args or "target" in parsed.args:
                return self._fail("SYNTAX")
            sector = parsed.args["sector"]
            if not valid_sector(sector):
                return self._fail("BAD_ARG")
            self._record()
            unit.sector = sector
            unit.status = MARCHING
            self.world.tick += 1
            return True, [f"OK ORDER id={uid} action=march sector={sector} "
                          f"status={MARCHING} tick={self.world.tick}"]
        if action == "fortify":
            if "sector" in parsed.args or "target" in parsed.args:
                return self._fail("SYNTAX")
            self._record()
            unit.status = FORTIFIED
            self.world.tick += 1
            return True, [f"OK ORDER id={uid} action=fortify status={FORTIFIED} "
                          f"tick={self.world.tick}"]
        if action == "rally":
            if "sector" in parsed.args or "target" in parsed.args:
                return self._fail("SYNTAX")
            if self.registry.total_upkeep() + 2 > self.world.supply:
                return self._fail("SUPPLY")
            self._record()
            unit.power = unit.power + 10
            unit.upkeep = unit.upkeep + 2
            unit.status = GARRISON
            self.world.tick += 1
            left = self.world.supply - self.registry.total_upkeep()
            return True, [f"OK ORDER id={uid} action=rally power={unit.power} "
                          f"upkeep={unit.upkeep} supply_left={left} tick={self.world.tick}"]
        if action == "disband":
            if "sector" in parsed.args or "target" in parsed.args:
                return self._fail("SYNTAX")
            self._record()
            self.registry.remove(uid)
            self.world.tick += 1
            return True, [f"OK ORDER id={uid} action=disband removed=1 "
                          f"units={self.registry.count()} tick={self.world.tick}"]
        if "target" not in parsed.args or "sector" in parsed.args:
            return self._fail("SYNTAX")
        target_id = parsed.args["target"]
        if not valid_id(target_id) or target_id == uid:
            return self._fail("BAD_ARG")
        target = self.registry.get(target_id)
        if target is None:
            return self._fail("NOT_FOUND")
        self._record()
        attacker_score = battle_score(unit, True)
        defender_score = battle_score(target, False)
        if attacker_score >= defender_score:
            winner, loser = unit, target
            sector = target.sector
            self.registry.remove(target.uid)
            after_battle(winner, loser)
            winner.sector = sector
        else:
            winner, loser = target, unit
            self.registry.remove(unit.uid)
            after_battle(winner, loser)
        self.world.tick += 1
        return True, [f"OK ORDER id={uid} action=assault winner={winner.uid} "
                      f"loser={loser.uid} power={winner.power} sector={winner.sector} "
                      f"tick={self.world.tick}"]
