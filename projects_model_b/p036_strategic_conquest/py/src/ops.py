"""Stateful campaign operations: initialization, recruitment, and combat turns."""
from domain import NEUTRAL, attack_power, defense_power, valid_identifier
from journal import JournalLog
from lexer import parse_integer
from registry import Registry


class OperationEngine:
    """Applies validated domain transitions against one registry and journal."""

    def __init__(self, registry: Registry, journal: JournalLog):
        self.registry = registry
        self.journal = journal

    def initialize(self, count_raw: str | None) -> tuple[str | None, dict]:
        """Create the map once and seed its rollback history."""
        if self.registry.initialized:
            return "ERR STATE", {}
        count, error = parse_integer(count_raw, 2, 12)
        if error is not None:
            return error, {}
        self.journal.clear()
        self.journal.record("init", self.registry)
        self.registry.create_world(count)
        return None, {"provinces": count, "turn": 0}

    def register(self, aid: str | None, owner: str | None, strength_raw: str | None) -> tuple[str | None, dict]:
        """Validate identity uniqueness and recruit a new army."""
        if not self.registry.initialized:
            return "ERR STATE", {}
        if not valid_identifier(aid) or not valid_identifier(owner) or owner == NEUTRAL:
            return "ERR ARG", {}
        strength, error = parse_integer(strength_raw, 1, 999)
        if error is not None:
            return error, {}
        if self.registry.get_army(aid) is not None:
            return "ERR EXISTS", {}
        self.journal.record("register", self.registry)
        army = self.registry.add_army(aid, owner, strength)
        return None, {"army": army, "turn": self.registry.turn}

    def act(self, aid: str | None, pid: str | None) -> tuple[str | None, dict]:
        """Resolve reinforcement or one deterministic attack turn."""
        if not self.registry.initialized:
            return "ERR STATE", {}
        army = self.registry.get_army(aid) if aid is not None else None
        province = self.registry.get_province(pid) if pid is not None else None
        if army is None or province is None:
            return "ERR NOTFOUND", {}
        self.journal.record("act", self.registry)
        if army.owner == province.owner:
            province.garrison += army.strength
            self.registry.remove_army(army.aid)
            self.registry.turn += 1
            result = "reinforced"
            strength = 0
        else:
            attack = attack_power(army, province)
            defense = defense_power(province)
            if attack >= defense:
                province.owner = army.owner
                province.garrison = 1 + (attack - defense) // 5
                army.strength = max(1, army.strength - defense // 7)
                result = "captured"
            else:
                province.garrison = max(1, province.garrison - attack // 6)
                army.strength = max(1, army.strength - defense // 6)
                result = "repelled"
            army.location = province.pid
            strength = army.strength
            self.registry.turn += 1
        payload = {
            "army": army,
            "province": province,
            "result": result,
            "strength": strength,
            "turn": self.registry.turn,
        }
        return None, payload
