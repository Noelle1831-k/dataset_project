"""Transaction journal with inverse-operation rollback replay."""
from dataclasses import dataclass

MAX_RECORDS = 2000


@dataclass
class JournalRecord:
    """Reversible description of one successful mutation."""
    action: str
    plan_id: str
    previous_weekly: int = 0
    previous_goal: str = ""


class JournalLog:
    """Bounded LIFO log of mutations and their prior values."""

    def __init__(self, limit=MAX_RECORDS):
        self._records = []
        self._limit = limit

    def record(self, action, plan_id, previous_weekly=0, previous_goal=""):
        """Append a transaction, returning False when the log is full."""
        if len(self._records) >= self._limit:
            return False
        self._records.append(
            JournalRecord(action, plan_id, previous_weekly, previous_goal)
        )
        return True

    def undo(self, registry):
        """Apply the inverse of the newest mutation."""
        if not self._records:
            return None
        record = self._records.pop()
        if record.action == "PLAN":
            registry.remove(record.plan_id)
        elif record.action == "LOG":
            plan = registry.get(record.plan_id)
            if plan is None or not plan.sessions:
                return None
            plan.sessions.pop()
        elif record.action == "ADJUST":
            plan = registry.get(record.plan_id)
            if plan is None:
                return None
            plan.weekly = record.previous_weekly
            plan.goal = record.previous_goal
        return (record.action, record.plan_id)

    def depth(self):
        """Return the number of undoable transactions."""
        return len(self._records)

    def is_empty(self):
        """Report whether rollback history is exhausted."""
        return not self._records
