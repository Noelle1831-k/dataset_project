"""Stateful command policies for the Ultra Blaster run."""

from typing import Dict, Tuple

import domain
import lexer
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Applies validated mutations and returns canonical response lines."""

    def __init__(self) -> None:
        self.active = False
        self.world: Dict[str, object] = {}
        self.registry = Registry()
        self.journal = JournalLog()

    def _require_run(self) -> bool:
        return bool(self.active)

    def init(self, args: Dict[str, str]) -> str:
        lexer.no_extra_args(args, ("callsign", "weapon", "hull", "shield", "energy", "credits"))
        callsign = lexer.string_arg(args, "callsign", "ACE")
        if not domain.valid_identifier(callsign):
            raise lexer.LexError("ERR ARG callsign")
        weapon = lexer.choice_arg(args, "weapon", "mk1", tuple(domain.WEAPON_FACTORS))
        hull = lexer.int_arg(args, "hull", 100, 1, domain.HULL_CAP)
        shield = lexer.int_arg(args, "shield", 100, 0, domain.SHIELD_CAP)
        energy = lexer.int_arg(args, "energy", 100, 0, domain.ENERGY_CAP)
        credits = lexer.int_arg(args, "credits", 100, 0, 1000)
        self.world = domain.build_world(callsign, weapon, hull, shield, energy, credits)
        self.registry.reset()
        self.journal.clear()
        self.active = True
        return ("OK INIT callsign=%s weapon=%s hull=%d shield=%d energy=%d credits=%d total=0"
                % (callsign, weapon, hull, shield, energy, credits))

    def deploy(self, args: Dict[str, str]) -> str:
        if not self._require_run():
            raise lexer.LexError("ERR STATE")
        lexer.no_extra_args(args, ("id", "hull", "threat", "bounty"))
        identifier = lexer.string_arg(args, "id", "E1")
        if not domain.valid_identifier(identifier):
            raise lexer.LexError("ERR ARG id")
        hull = lexer.int_arg(args, "hull", 40, 1, 1000)
        threat = lexer.int_arg(args, "threat", 1, 0, 5)
        bounty = lexer.int_arg(args, "bounty", 10, 0, 500)
        if self.registry.contains(identifier):
            raise lexer.LexError("ERR EXISTS")
        self.journal.record(self.world, self.registry.ordered())
        self.registry.add(domain.build_enemy(identifier, hull, threat, bounty))
        return ("OK DEPLOY id=%s hull=%d threat=%d bounty=%d total=%d"
                % (identifier, hull, threat, bounty, self.registry.size()))

    def fire(self, args: Dict[str, str]) -> str:
        if not self._require_run():
            raise lexer.LexError("ERR STATE")
        if bool(self.world["gameover"]):
            raise lexer.LexError("ERR STATE")
        lexer.no_extra_args(args, ("target", "power"))
        target = lexer.string_arg(args, "target", "")
        if not domain.valid_identifier(target):
            raise lexer.LexError("ERR ARG target")
        power = lexer.int_arg(args, "power", 1, 1, 9)
        enemy = self.registry.get(target)
        if enemy is None:
            raise lexer.LexError("ERR NOTFOUND")
        if int(enemy["hull"]) <= 0:
            raise lexer.LexError("ERR TARGET")
        cost = power * 4
        if int(self.world["energy"]) < cost:
            raise lexer.LexError("ERR ENERGY")
        factor = domain.WEAPON_FACTORS[str(self.world["weapon"])]
        damage = power * factor
        self.journal.record(self.world, self.registry.ordered())
        before = int(enemy["hull"])
        enemy["hull"] = max(0, before - damage)
        destroyed = 1 if before > 0 and int(enemy["hull"]) == 0 else 0
        if destroyed:
            reward = int(enemy["bounty"]) + int(enemy["threat"]) * 5
            self.world["score"] = int(self.world["score"]) + reward
            self.world["credits"] = int(self.world["credits"]) + int(enemy["bounty"])
        self.world["energy"] = int(self.world["energy"]) - cost
        return ("OK FIRE id=%s damage=%d hull=%d destroyed=%d score=%d energy=%d credits=%d"
                % (target, damage, int(enemy["hull"]), destroyed, int(self.world["score"]),
                   int(self.world["energy"]), int(self.world["credits"])))

    def boost(self, args: Dict[str, str]) -> str:
        if not self._require_run():
            raise lexer.LexError("ERR STATE")
        if bool(self.world["gameover"]):
            raise lexer.LexError("ERR STATE")
        lexer.no_extra_args(args, ("kind", "amount"))
        kind = lexer.choice_arg(args, "kind", "shield", ("shield", "energy", "hull"))
        amount = lexer.int_arg(args, "amount", 10, 1, 100)
        cost = amount * 2 if kind == "hull" else amount
        cap = domain.HULL_CAP if kind == "hull" else domain.SHIELD_CAP
        current = int(self.world[kind])
        if current + amount > cap:
            raise lexer.LexError("ERR CAP")
        if int(self.world["credits"]) < cost:
            raise lexer.LexError("ERR CREDITS")
        self.journal.record(self.world, self.registry.ordered())
        self.world[kind] = current + amount
        self.world["credits"] = int(self.world["credits"]) - cost
        return ("OK BOOST kind=%s hull=%d shield=%d energy=%d credits=%d"
                % (kind, int(self.world["hull"]), int(self.world["shield"]),
                   int(self.world["energy"]), int(self.world["credits"])))

    def step(self, args: Dict[str, str]) -> str:
        if not self._require_run():
            raise lexer.LexError("ERR STATE")
        if bool(self.world["gameover"]):
            raise lexer.LexError("ERR STATE")
        lexer.no_extra_args(args, ("ticks",))
        ticks = lexer.int_arg(args, "ticks", 1, 1, 20)
        self.journal.record(self.world, self.registry.ordered())
        total_damage = 0
        enemies = self.registry.ordered()
        for _ in range(ticks):
            self.world["tick"] = int(self.world["tick"]) + 1
            self.world["energy"] = min(domain.ENERGY_CAP, int(self.world["energy"]) + 2)
            for enemy in enemies:
                if int(enemy["hull"]) <= 0:
                    continue
                raw = int(enemy["threat"]) * 2
                total_damage += raw
                shield, hull = domain.absorb_damage(
                    int(self.world["shield"]), int(self.world["hull"]), raw)
                self.world["shield"] = shield
                self.world["hull"] = hull
            if int(self.world["hull"]) <= 0:
                self.world["gameover"] = True
        return ("OK STEP ticks=%d tick=%d damage=%d hull=%d shield=%d energy=%d credits=%d gameover=%d"
                % (ticks, int(self.world["tick"]), total_damage, int(self.world["hull"]),
                   int(self.world["shield"]), int(self.world["energy"]),
                   int(self.world["credits"]), 1 if bool(self.world["gameover"]) else 0))

    def undo(self, args: Dict[str, str]) -> str:
        if not self._require_run():
            raise lexer.LexError("ERR STATE")
        lexer.no_extra_args(args, ("count",))
        count = lexer.int_arg(args, "count", 1, 1, 10)
        restored = self.journal.rollback(count)
        if restored is None:
            raise lexer.LexError("ERR UNDO")
        self.world, enemies = restored
        self.registry.restore(enemies)
        return ("OK UNDO count=%d tick=%d total=%d score=%d"
                % (count, int(self.world["tick"]), self.registry.size(),
                   int(self.world["score"])))

    def context(self) -> Tuple[Dict[str, object], Registry]:
        return self.world, self.registry
