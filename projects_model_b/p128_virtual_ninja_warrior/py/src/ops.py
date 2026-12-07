"""Stateful roster operations, movement policy, and alert thresholds."""
import domain
from domain import make_ninja, status_for, tier_for, tier_rank
from lexer import LexError, parse_ident, parse_int
from journal import Journal
from registry import Registry


def require(args, count):
    """Enforce exact positional arity."""
    if len(args) != count:
        raise LexError("ARGS")


class OperationEngine:
    """Applies mutating commands and records undo entries."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def register(self, args):
        """Create and index a ninja from five positional fields."""
        require(args, 5)
        ident = parse_ident(args[0], 16)
        name = parse_ident(args[1], 24)
        hp = parse_int(args[2], 1, 100)
        stamina = parse_int(args[3], 0, 100)
        stealth = parse_int(args[4], 0, 100)
        ninja = make_ninja(ident, name, hp, stamina, stealth)
        if not self.registry.add(ninja):
            raise LexError("EXISTS")
        self.journal.record("add", ident)
        return [f"OK REGISTER id={ident} name={name} hp={hp} stamina={stamina} stealth={stealth}"]

    def update(self, args):
        """Replace vital statistics and keep status coherent."""
        require(args, 4)
        ident = parse_ident(args[0], 16)
        hp = parse_int(args[1], 0, 100)
        stamina = parse_int(args[2], 0, 100)
        stealth = parse_int(args[3], 0, 100)
        old = self.registry.get(ident)
        if old is None:
            raise LexError("NOT_FOUND")
        self.journal.record("set", ident, old)
        old.hp, old.stamina, old.stealth = hp, stamina, stealth
        old.status = status_for(hp)
        return [f"OK UPDATE id={ident} hp={hp} stamina={stamina} stealth={stealth} status={old.status}"]

    def remove(self, args):
        """Remove one existing ninja and retain a before-image."""
        require(args, 1)
        ident = parse_ident(args[0], 16)
        old = self.registry.get(ident)
        if old is None:
            raise LexError("NOT_FOUND")
        self.registry.remove(ident)
        self.journal.record("del", ident, old)
        return [f"OK REMOVE id={ident}"]

    def move(self, args):
        """Advance a ninja, spending stamina and accumulating mission score."""
        require(args, 2)
        ident = parse_ident(args[0], 16)
        distance = parse_int(args[1], 1, 1000)
        old = self.registry.get(ident)
        if old is None:
            raise LexError("NOT_FOUND")
        if old.hp <= 0:
            raise LexError("DOWN")
        cost = (distance + 4) // 5
        if old.stamina < cost:
            raise LexError("NO_STAMINA")
        before_rank = tier_rank(old.score)
        self.journal.record("set", ident, old)
        old.stamina -= cost
        old.hp = max(0, old.hp - distance // 50)
        old.score += distance * 2 + old.stealth // 10
        old.missions += 1
        old.status = status_for(old.hp)
        lines = [f"OK MOVE id={ident} score={old.score} hp={old.hp} stamina={old.stamina} missions={old.missions}"]
        if tier_rank(old.score) > before_rank:
            lines.append(f"ALERT PROMOTED id={ident} tier={tier_for(old.score)}")
        if old.stamina <= 10:
            lines.append(f"ALERT STAMINA_LOW id={ident}")
        if 0 < old.hp <= 20:
            lines.append(f"ALERT HP_LOW id={ident}")
        if old.hp == 0:
            lines.append(f"ALERT DOWN id={ident}")
        return lines

    def rollback(self, args):
        """Replay undo records in reverse order."""
        require(args, 1)
        steps = parse_int(args[0], 1, 1000)
        undone = self.journal.rollback(steps, self.registry)
        return [f"OK ROLLBACK steps={undone} remaining={self.journal.depth()}"]
