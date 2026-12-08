"""Transaction journal: snapshot capture and rollback replay."""


class JournalLog:
    """Stack of pre-action company snapshots."""

    def __init__(self):
        self.snapshots = []

    def record(self, company):
        """Capture the state that precedes the next committed action."""
        self.snapshots.append(company.copy())
        return len(self.snapshots)

    def depth(self):
        """Number of rollback steps currently available."""
        return len(self.snapshots)

    def can_undo(self, count):
        """True when `count` snapshots can be popped."""
        return 1 <= count <= len(self.snapshots)

    def rollback(self, count):
        """Restore the snapshot before the oldest of `count` actions."""
        if not self.can_undo(count):
            return None
        base = len(self.snapshots) - count
        restored = self.snapshots[base].copy()
        del self.snapshots[base:]
        return restored


def replay(company, actions):
    """Rebuild a company by re-applying a live action list from scratch."""
    from domain import apply_effect

    state = company.copy()
    for action in actions:
        if action.status == 0:
            apply_effect(state, action.kind, action.amount)
    return state


def audit_summary(journal):
    """Compact textual audit trail of recorded snapshot turns."""
    turns = [snapshot.turn for snapshot in journal.snapshots]
    if not turns:
        return "JOURNAL empty"
    return "JOURNAL depth=%d first=%d last=%d" % (len(turns), turns[0], turns[-1])


