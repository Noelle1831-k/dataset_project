"""Stateful operations and combat policy for Metal Assault."""
from domain import ACTIVE, KIA, apply_damage, build_unit
from journal import JournalLog
from registry import Repository


class OperationEngine:
    """Coordinates repository mutations with journal recording."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()

    def init(self, capacity):
        """Start a clean mission with the selected roster capacity."""
        self.repo.clear(capacity)
        self.journal.clear()
        return ["OK INIT capacity=%d count=0" % capacity]

    def register(self, eid, role, hp, atk):
        """Add one valid unit, rejecting duplicate or over-capacity rosters."""
        if self.repo.get(eid) is not None:
            return False, "DUP_ID", []
        unit = build_unit(eid, role, hp, atk)
        if unit is None:
            return False, "BAD_VALUE", []
        if len(self.repo.units) >= self.repo.capacity:
            return False, "FULL", []
        self.journal.record(self.repo)
        self.repo.add(unit)
        return True, "", ["OK REGISTER id=%s role=%s hp=%d atk=%d" % (eid, role, hp, atk)]

    def engage(self, attacker_id, target_id, power):
        """Resolve an exact integer strike between two stored units."""
        if attacker_id == target_id:
            return False, "SAME_ID", []
        attacker = self.repo.get(attacker_id)
        target = self.repo.get(target_id)
        if attacker is None or target is None:
            return False, "NOT_FOUND", []
        if attacker.status != ACTIVE:
            return False, "KIA", []
        if target.status != ACTIVE:
            return False, "TARGET_DOWN", []
        self.journal.record(self.repo)
        damage = attacker.atk + power
        was_active = target.status == ACTIVE
        apply_damage(target, damage)
        if was_active and target.status == KIA:
            attacker.kills += 1
        line = "HIT attacker=%s target=%s damage=%d hp=%d status=%s" % (
            attacker_id, target_id, damage, target.hp, target.status)
        return True, "", [line]

    def remove(self, eid):
        """Remove a unit and preserve the prior roster for undo."""
        if self.repo.get(eid) is None:
            return False, "NOT_FOUND", []
        self.journal.record(self.repo)
        self.repo.remove(eid)
        return True, "", ["OK REMOVE id=%s" % eid]

    def rollback(self, steps):
        """Undo a bounded number of successful mutations."""
        actual = self.journal.undo(self.repo, steps)
        return ["OK ROLLBACK undone=%d journal=%d count=%d" % (
            actual, self.journal.remaining(), len(self.repo.units))]
