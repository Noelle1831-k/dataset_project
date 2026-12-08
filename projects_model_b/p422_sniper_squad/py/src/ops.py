"""Stateful squad operations with budget and assignment policy gates."""

from lexer import bounded_int, exact_keys, token_id
from domain import (
    ASSIGNED, CLEARED, FAILED, OPEN, READY,
    build_mission, build_sniper, mission_target, power_of, sniper_cost,
)


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _online(self):
        if not self.registry.initialized:
            raise ValueError("no_init")

    def _commit(self):
        self.journal.commit(self.registry.snapshot())

    def init(self, pairs):
        exact_keys(pairs, ("budget",))
        budget = bounded_int(pairs["budget"], 0, 1000000)
        if self.registry.initialized:
            raise ValueError("state")
        self.registry.reset(budget)
        self.journal.reset(self.registry.snapshot())
        return [f"OK INIT budget={budget}"]

    def recruit(self, pairs):
        self._online()
        exact_keys(pairs, ("id", "skill", "stealth", "weapon"))
        ident = token_id(pairs["id"])
        skill = bounded_int(pairs["skill"], 0, 100)
        stealth = bounded_int(pairs["stealth"], 0, 100)
        sniper = build_sniper(ident, skill, stealth, pairs["weapon"])
        if ident in self.registry.snipers:
            raise ValueError("dup")
        cost = sniper_cost(skill, stealth, sniper["weapon"])
        if self.registry.budget < cost:
            raise ValueError("budget")
        self.registry.budget -= cost
        self.registry.add_sniper(sniper)
        self._commit()
        return [f"OK RECRUIT id={ident} cost={cost} budget={self.registry.budget}"]

    def mission(self, pairs):
        self._online()
        exact_keys(pairs, ("id", "threat", "difficulty", "reward"))
        ident = token_id(pairs["id"])
        threat = bounded_int(pairs["threat"], 10, 240)
        difficulty = bounded_int(pairs["difficulty"], 1, 5)
        reward = bounded_int(pairs["reward"], 0, 1000)
        mission = build_mission(ident, threat, difficulty, reward)
        if ident in self.registry.missions:
            raise ValueError("dup")
        self.registry.add_mission(mission)
        self._commit()
        return [f"OK MISSION id={ident} target={mission_target(threat, difficulty)}"]

    def assign(self, pairs):
        self._online()
        exact_keys(pairs, ("sniper", "mission"))
        sniper = self.registry.sniper(token_id(pairs["sniper"]))
        mission = self.registry.mission(token_id(pairs["mission"]))
        if sniper is None or mission is None:
            raise ValueError("not_found")
        if sniper["status"] != READY or mission["status"] != OPEN:
            raise ValueError("conflict")
        sniper["status"] = ASSIGNED
        mission["status"] = ASSIGNED
        mission["sniper"] = sniper["id"]
        self._commit()
        return [
            "OK ASSIGN sniper={} mission={} power={} target={}".format(
                sniper["id"], mission["id"], power_of(sniper), mission_target(mission["threat"], mission["difficulty"])
            )
        ]

    def fire(self, pairs):
        self._online()
        exact_keys(pairs, ("mission",))
        mission = self.registry.mission(token_id(pairs["mission"]))
        if mission is None:
            raise ValueError("not_found")
        if mission["status"] != ASSIGNED:
            raise ValueError("conflict")
        sniper = self.registry.sniper(mission["sniper"])
        if sniper is None:
            raise ValueError("state")
        power = power_of(sniper)
        target = mission_target(mission["threat"], mission["difficulty"])
        sniper["status"] = READY
        if power >= target:
            mission["status"] = CLEARED
            sniper["cleared"] += 1
            self.registry.budget += mission["reward"]
            result, extra = "SUCCESS", f"reward={mission['reward']}"
        else:
            mission["status"] = FAILED
            penalty = 5 * mission["difficulty"]
            self.registry.budget -= penalty
            result, extra = "FAIL", f"penalty={penalty}"
        self._commit()
        return [
            f"OK FIRE mission={mission['id']} result={result} power={power} target={target} "
            f"{extra} budget={self.registry.budget}"
        ]
