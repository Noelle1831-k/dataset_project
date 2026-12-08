"""Stateful operations, policy checks and alert thresholds."""
from domain import ABILITIES, DIRS, WEAPONS, RunState, apply_upgrade, clamp, spawn_enemies, upgrade_cost, upgrade_level
from journal import JournalLog
from lexer import decode_int, validate_keys
from registry import EnemyRegistry


class OperationEngine:
    """Owns the run state and applies every mutating command."""

    def __init__(self):
        self.state = RunState()
        self.registry = EnemyRegistry()
        self.journal = JournalLog()

    def _snap(self):
        self.journal.record(self.state, self.registry.enemies)

    def _bad(self, code):
        return False, code, []

    def init(self, pairs):
        """Create a run after strict integer and level checks."""
        if not validate_keys(pairs, ("level", "hp", "ammo", "score")):
            return self._bad("SYNTAX")
        values = [decode_int(pairs[key], low, high) for key, low, high in
                  (("level", 1, 20), ("hp", 10, 500), ("ammo", 1, 999), ("score", 0, 999999))]
        if any(value is None for value in values):
            return self._bad("RANGE")
        if self.state.initialized:
            return self._bad("ALREADY_INIT")
        level, hp, ammo, score = values
        self.state = RunState(True, level, hp, hp, ammo, score)
        self.registry.replace(spawn_enemies(level))
        self.journal.clear()
        line = f"OK INIT level={level} enemies={self.registry.count()} hp={hp} ammo={ammo} score={score} pos=0,0 turn=0"
        return True, "", [line]

    def move(self, pairs):
        """Move inside the eight-by-eight arena and count the turn."""
        if not validate_keys(pairs, ("dir",), ("steps",)):
            return self._bad("SYNTAX")
        if not self.state.initialized:
            return self._bad("NOT_INIT")
        direction = pairs["dir"].lower()
        if direction not in DIRS:
            return self._bad("RANGE")
        steps = decode_int(pairs.get("steps", "1"), 1, 3)
        if steps is None:
            return self._bad("RANGE")
        self._snap()
        dx, dy = DIRS[direction]
        self.state.x = clamp(self.state.x + dx * steps, 0, 7)
        self.state.y = clamp(self.state.y + dy * steps, 0, 7)
        self.state.turn += 1
        self.state.moves += 1
        return True, "", [f"OK MOVE dir={direction} steps={steps} pos={self.state.x},{self.state.y} turn={self.state.turn}"]

    def engage(self, pairs):
        """Apply one weapon strike, ammo cost, bounty and kill counters."""
        if not validate_keys(pairs, ("target", "weapon")):
            return self._bad("SYNTAX")
        if not self.state.initialized:
            return self._bad("NOT_INIT")
        target_id = decode_int(pairs["target"], 1, 99)
        weapon = pairs["weapon"].lower()
        if target_id is None or weapon not in WEAPONS:
            return self._bad("RANGE")
        enemy = self.registry.get(target_id)
        if enemy is None:
            return self._bad("NOT_FOUND")
        if enemy.status != "alive":
            return self._bad("DEAD")
        base, cost = WEAPONS[weapon]
        if self.state.ammo < cost:
            return self._bad("AMMO")
        self._snap()
        damage = base + self.state.damage_level * 5
        actual = min(damage, enemy.hp)
        enemy.hp -= actual
        self.state.damage_dealt += actual
        self.state.ammo -= cost
        self.state.turn += 1
        killed = enemy.hp == 0
        if killed:
            enemy.status = "dead"
            self.state.kills += 1
            self.state.score += enemy.bounty
        line = f"OK ENGAGE target={target_id} weapon={weapon} damage={actual} hp_left={enemy.hp} status={enemy.status} score={self.state.score} ammo={self.state.ammo} turn={self.state.turn}"
        return True, "", [line]

    def upgrade(self, pairs):
        """Spend score on one capped ability track."""
        if not validate_keys(pairs, ("ability",)):
            return self._bad("SYNTAX")
        if not self.state.initialized:
            return self._bad("NOT_INIT")
        ability = pairs["ability"].lower()
        if ability not in ABILITIES:
            return self._bad("RANGE")
        level = upgrade_level(self.state, ability)
        if level >= 5:
            return self._bad("RANGE")
        cost = upgrade_cost(ability, level)
        if self.state.score < cost:
            return self._bad("SCORE")
        self._snap()
        self.state.score -= cost
        apply_upgrade(self.state, ability)
        self.state.upgrades += 1
        self.state.turn += 1
        line = f"OK UPGRADE ability={ability} level={level + 1} cost={cost} score={self.state.score} ammo={self.state.ammo} turn={self.state.turn}"
        return True, "", [line]

    def rollback(self, pairs):
        """Restore the prior snapshot and report remaining depth."""
        if pairs is None or pairs:
            return self._bad("SYNTAX")
        if not self.state.initialized:
            return self._bad("NOT_INIT")
        snapshot = self.journal.undo()
        if snapshot is None:
            return self._bad("EMPTY")
        self.state, enemies = snapshot
        self.registry.replace(enemies)
        line = f"OK ROLLBACK turn={self.state.turn} score={self.state.score} depth={self.journal.depth()}"
        return True, "", [line]
