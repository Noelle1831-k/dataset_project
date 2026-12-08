"""Stateful domain operations with validation and policy thresholds."""

from lexer import decode_int, decode_word, require_keys
from domain import MAX_STAT, build_enemy, build_ship, kill_reward, valid_kind


class OperationEngine:
    """Apply authenticated mutations while recording journal checkpoints."""

    def __init__(self, registry, journal):
        self.reg = registry
        self.journal = journal

    def _encode(self, text):
        return decode_int(text)

    def init(self, fields):
        """Reset the run from exactly power, hull, and shield inputs."""
        bad = require_keys(fields, ("power", "hull", "shield"))
        if bad:
            return [f"ERR {bad}"]
        values = [self._encode(fields[key]) for key in ("power", "hull", "shield")]
        if any(value is None for value in values):
            return ["ERR TYPE"]
        power, hull, shield = values
        if not (1 <= power <= 100 and 1 <= hull <= 100 and 0 <= shield <= 100):
            return ["ERR RANGE"]
        self.journal.clear()
        self.reg.reset(build_ship(power, hull, shield))
        return [f"OK INIT power={power} hull={hull} shield={shield} fuel=100"]

    def spawn(self, fields):
        """Register one validated enemy and expose the new active count."""
        bad = require_keys(fields, ("id", "type", "x", "y", "hp"))
        if bad:
            return [f"ERR {bad}"]
        ident = decode_word(fields["id"])
        kind = fields["type"].lower()
        vals = [self._encode(fields[key]) for key in ("x", "y", "hp")]
        if ident is None or any(value is None for value in vals):
            return ["ERR TYPE"]
        if not valid_kind(kind):
            return ["ERR TYPE"]
        x, y, hp = vals
        if not (0 <= x <= 1000 and 0 <= y <= 1000 and 1 <= hp <= 500):
            return ["ERR RANGE"]
        if self.reg.lookup(ident) is not None:
            return ["ERR EXISTS"]
        self.journal.record(self.reg.snapshot())
        self.reg.register(build_enemy(ident, kind, x, y, hp))
        return [f"OK SPAWN id={ident} type={kind} active={len(self.reg.active_enemies())}"]

    def fire(self, fields):
        """Damage one active target and award exact destruction rewards."""
        bad = require_keys(fields, ("id", "damage"))
        if bad:
            return [f"ERR {bad}"]
        ident = decode_word(fields["id"])
        damage = self._encode(fields["damage"])
        if ident is None or damage is None:
            return ["ERR TYPE"]
        if not 1 <= damage <= 100:
            return ["ERR RANGE"]
        enemy = self.reg.lookup(ident)
        if enemy is None:
            return ["ERR NOT_FOUND"]
        if enemy.status != "active":
            return ["ERR EMPTY"]
        if damage > self.reg.ship.power:
            return ["ERR POWER"]
        self.journal.record(self.reg.snapshot())
        enemy.hp = max(0, enemy.hp - damage)
        outcome = "active"
        if enemy.hp == 0:
            enemy.status = "destroyed"
            points, credits = kill_reward(enemy)
            self.reg.ship.score += points
            self.reg.ship.credits += credits
            self.reg.ship.kills += 1
            outcome = "destroyed"
        return [f"OK FIRE id={ident} damage={damage} hp={enemy.hp} status={outcome}"]

    def move(self, fields):
        """Translate the ship within sector bounds using distance fuel cost."""
        bad = require_keys(fields, ("dx", "dy"))
        if bad:
            return [f"ERR {bad}"]
        dx, dy = self._encode(fields["dx"]), self._encode(fields["dy"])
        if dx is None or dy is None:
            return ["ERR TYPE"]
        if not (-100 <= dx <= 100 and -100 <= dy <= 100):
            return ["ERR RANGE"]
        nx, ny = self.reg.ship.x + dx, self.reg.ship.y + dy
        if not (0 <= nx <= 1000 and 0 <= ny <= 1000):
            return ["ERR BOUNDS"]
        cost = (abs(dx) + abs(dy) + 9) // 10
        if cost > self.reg.ship.fuel:
            return ["ERR FUEL"]
        self.journal.record(self.reg.snapshot())
        self.reg.ship.x, self.reg.ship.y = nx, ny
        self.reg.ship.fuel -= cost
        return [f"OK MOVE x={nx} y={ny} fuel={self.reg.ship.fuel} cost={cost}"]

    def upgrade(self, fields):
        """Spend credits to raise one capped ship statistic."""
        bad = require_keys(fields, ("stat", "amount"))
        if bad:
            return [f"ERR {bad}"]
        stat = fields["stat"].lower()
        amount = self._encode(fields["amount"])
        if amount is None or stat not in ("power", "hull", "shield"):
            return ["ERR TYPE"]
        if not 1 <= amount <= 10:
            return ["ERR RANGE"]
        current = getattr(self.reg.ship, stat)
        if current + amount > MAX_STAT:
            return ["ERR CAP"]
        cost = amount * 8
        if self.reg.ship.credits < cost:
            return ["ERR CREDITS"]
        self.journal.record(self.reg.snapshot())
        setattr(self.reg.ship, stat, current + amount)
        self.reg.ship.credits -= cost
        return [f"OK UPGRADE stat={stat} value={current + amount} cost={cost} credits={self.reg.ship.credits}"]

    def rollback(self, fields):
        """Revert the requested number of mutations or reject empty history."""
        bad = require_keys(fields, ("steps",))
        if bad:
            return [f"ERR {bad}"]
        steps = self._encode(fields["steps"])
        if steps is None:
            return ["ERR TYPE"]
        if not 1 <= steps <= 20:
            return ["ERR RANGE"]
        if not self.journal.rollback(self.reg, steps):
            return ["ERR EMPTY"]
        return [f"OK ROLLBACK steps={steps}"]
