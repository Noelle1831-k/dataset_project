"""Stateful hero actions, policy rules and threshold transitions."""

from domain import ACTIONS, CLASSES, LIMITS, copy_hero, make_hero, refresh, valid_id
from lexer import normalized, to_int


class OperationEngine:
    """Applies validated commands to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, values, hero_id):
        """Create one hero after domain-level validation."""
        if not valid_id(hero_id) or "class" not in values:
            return "ERR ARGS"
        hero_class = normalized(values["class"])
        if hero_class not in CLASSES:
            return "ERR CLASS"
        fields = {}
        for key, (low, high) in LIMITS.items():
            if key not in values:
                return "ERR ARGS"
            number = to_int(values[key], low, high)
            if number is None:
                return "ERR ARGS"
            fields[key] = number
        fields["hero"] = hero_id
        fields["class"] = hero_class
        hero = make_hero(fields)
        if not self.registry.add(hero):
            return "ERR DUP_ID"
        return "OK REGISTER id=%s score=%d" % (hero_id, hero["score"])

    def act(self, values, hero_id):
        """Execute one turn and record a pre-action snapshot."""
        action = normalized(values.get("action", ""))
        power = to_int(values.get("power", ""), 0, 99)
        if action not in ACTIONS:
            return "ERR ACTION"
        if power is None:
            return "ERR ARGS"
        hero = self.registry.get(hero_id)
        if hero is None:
            return "ERR NOTFOUND"
        if hero["status"] == "fallen":
            return "ERR DEAD"
        self.journal.record(hero)
        hero["turns"] += 1
        result = self._apply(hero, action, power)
        refresh(hero)
        self.registry.replace(hero)
        self.registry.note_action()
        return ("OK ACT id=%s action=%s result=%s hp=%d gold=%d score=%d"
                % (hero_id, action, result, hero["hp"], hero["gold"], hero["score"]))

    def _apply(self, hero, action, power):
        """Mutate a working copy according to the selected action policy."""
        if action == "attack":
            threat = hero["floor"] * 8 + 20
            strike = hero["atk"] + power
            if strike >= threat:
                hero["kills"] += 1
                hero["gold"] += 8 + hero["floor"]
                return "win"
            damage = (threat - strike) // 2 + 1
            hero["hp"] -= damage
            hero["gold"] = max(0, hero["gold"] - damage // 2)
            return "down" if hero["hp"] == 0 else "hurt"
        if action == "guard":
            hero["hp"] = min(hero["max_hp"], hero["hp"] + hero["def"] + power // 2 + 2)
            return "guard"
        if action == "search":
            hero["gold"] += power * 3 + hero["floor"] * 2 + 5
            trap = 0 if power < 8 else (power - 8) // 2 + 1
            hero["hp"] -= trap
            return "down" if hero["hp"] == 0 else ("trap" if trap else "loot")
        hero["hp"] = min(hero["max_hp"], hero["hp"] + 4 + power)
        return "rest"

    def rollback(self, values, hero_id, steps):
        """Restore exactly the state preceding the newest `steps` actions."""
        if steps is None:
            return "ERR ARGS"
        hero = self.registry.get(hero_id)
        if hero is None:
            return "ERR NOTFOUND"
        snapshot = self.journal.replay(hero_id, steps)
        if snapshot is None:
            return "ERR HISTORY"
        self.registry.replace(snapshot)
        self.registry.note_rollback()
        restored = self.registry.get(hero_id)
        return ("OK ROLLBACK id=%s steps=%d score=%d turns=%d"
                % (hero_id, steps, restored["score"], restored["turns"]))
