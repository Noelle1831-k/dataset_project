"""Stateful combat policies, command execution and alert formatting."""
import domain
import lexer
import search
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Owns arena configuration, fighters and rollback history."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.config = {"rounds": 3, "maxhp": 100, "combo": 2}
        self.ready = False

    def execute(self, parsed):
        """Route INIT and all mutating commands; REPORT delegates to search."""
        command = parsed.command
        args = parsed.args
        if command == "INIT":
            return self._init(args)
        if not self.ready:
            raise lexer.CommandError("NOT_READY")
        if command == "SPAWN":
            return self._spawn(args)
        if command == "STRIKE":
            return self._strike(args)
        if command == "GUARD":
            return self._guard(args)
        if command == "SPECIAL":
            return self._special(args)
        if command == "REPORT":
            return search.report(self.registry, args)
        if command == "UNDO":
            return self._undo(args)
        raise lexer.CommandError("UNKNOWN_CMD")

    def _snapshot(self):
        return {
            "config": dict(self.config),
            "fighters": self.registry.snapshot(),
        }

    def _commit(self):
        return self.journal.commit(self._snapshot())

    def _init(self, args):
        lexer.require_keys(args, ("rounds", "maxhp", "combo"))
        rounds = lexer.arg_int(args, "rounds", 1, 20, 3)
        max_hp = lexer.arg_int(args, "maxhp", 10, 500, 100)
        combo = lexer.arg_int(args, "combo", 1, 5, 2)
        self.config = {"rounds": rounds, "maxhp": max_hp, "combo": combo}
        self.registry.reset()
        self.ready = True
        revision = self.journal.reset(self._snapshot())
        return [f"OK INIT rounds={rounds} maxhp={max_hp} combo={combo} revision={revision}"]

    def _spawn(self, args):
        lexer.require_keys(args, ("id", "hp", "atk"), ("id", "atk"))
        fighter_id = lexer.arg_text(args, "id")
        if not lexer.valid_id(fighter_id):
            raise lexer.CommandError("BAD_ARG", "id")
        attack = lexer.arg_int(args, "atk", 1, 100)
        hp = lexer.arg_int(args, "hp", 1, 500, self.config["maxhp"])
        if self.registry.find(fighter_id) is not None:
            raise lexer.CommandError("EXISTS")
        fighter = domain.make_fighter(fighter_id, hp, self.config["maxhp"], attack)
        self.registry.add(fighter)
        revision = self._commit()
        return [f"OK SPAWN id={fighter_id} hp={hp} atk={attack} revision={revision}"]

    def _resolve_pair(self, args):
        attacker_id = lexer.arg_text(args, "attacker")
        target_id = lexer.arg_text(args, "target")
        attacker = self.registry.find(attacker_id)
        target = self.registry.find(target_id)
        if attacker is None or target is None:
            raise lexer.CommandError("NOT_FOUND")
        if attacker_id == target_id:
            raise lexer.CommandError("STATE", "same_fighter")
        if not domain.active(attacker) or not domain.active(target):
            raise lexer.CommandError("STATE", "knocked_out")
        return attacker, target

    def _strike(self, args):
        lexer.require_keys(args, ("attacker", "target", "power", "combo"),
                           ("attacker", "target", "power", "combo"))
        attacker, target = self._resolve_pair(args)
        power = lexer.arg_int(args, "power", 0, 200)
        combo_n = lexer.arg_int(args, "combo", 1, 5)
        damage = power * (100 + combo_n * 20) // 100
        damage //= domain.apply_stance(target)
        domain.apply_damage(attacker, target, damage)
        attacker.meter = min(domain.MAX_METER, attacker.meter + combo_n * 10)
        loud = "yes" if combo_n >= self.config["combo"] else "no"
        revision = self._commit()
        return [f"OK STRIKE attacker={attacker.id} target={target.id} "
                f"damage={damage} hp={target.hp} combo={loud} "
                f"meter={attacker.meter} score={attacker.score} revision={revision}"]

    def _guard(self, args):
        lexer.require_keys(args, ("id", "mode"), ("id", "mode"))
        fighter_id = lexer.arg_text(args, "id")
        fighter = self.registry.find(fighter_id)
        if fighter is None:
            raise lexer.CommandError("NOT_FOUND")
        if not domain.active(fighter):
            raise lexer.CommandError("STATE", "knocked_out")
        mode = lexer.arg_text(args, "mode")
        try:
            mode = domain.normalize_guard(mode)
        except ValueError:
            raise lexer.CommandError("BAD_ARG", "mode")
        fighter.guard = mode
        revision = self._commit()
        return [f"OK GUARD id={fighter_id} mode={mode} revision={revision}"]

    def _special(self, args):
        lexer.require_keys(args, ("attacker", "target"), ("attacker", "target"))
        attacker, target = self._resolve_pair(args)
        if attacker.meter < domain.MAX_METER:
            raise lexer.CommandError("METER")
        damage = attacker.attack * 3 + 25
        damage //= domain.apply_stance(target)
        attacker.meter = 0
        domain.apply_damage(attacker, target, damage)
        revision = self._commit()
        return [f"OK SPECIAL attacker={attacker.id} target={target.id} "
                f"damage={damage} hp={target.hp} meter=0 "
                f"score={attacker.score} revision={revision}"]

    def _undo(self, args):
        lexer.require_keys(args, ("steps",), ("steps",))
        steps = lexer.arg_int(args, "steps", 1, 1599)
        snapshot = self.journal.undo(steps)
        if snapshot is None:
            raise lexer.CommandError("RANGE")
        self.config = dict(snapshot["config"])
        self.registry.restore(snapshot["fighters"])
        return [f"OK UNDO steps={steps} revision={self.journal.revision} "
                f"fighters={self.registry.count()}"]
