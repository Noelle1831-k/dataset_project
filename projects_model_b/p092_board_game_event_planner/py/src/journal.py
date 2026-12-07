"""Rollback journal for successful planning transactions."""
from domain import Plan


class JournalLog:
    """Records one ordered rollback stack per event."""

    def __init__(self):
        self._stacks = {}
        self._history = []

    def record_plan(self, event_id, plan):
        self._stacks.setdefault(event_id, []).append(plan)
        self._history.append(("PLAN", event_id, plan.seq))

    def drop_plan(self, event_id, seq):
        stack = self._stacks.get(event_id, [])
        kept = [plan for plan in stack if plan.seq != seq]
        if len(kept) != len(stack):
            self._history.append(("DROP", event_id, seq))
        self._stacks[event_id] = kept

    def undo_plan(self, event_id):
        stack = self._stacks.get(event_id, [])
        if not stack:
            return None
        plan = stack.pop()
        self._history.append(("UNDO", event_id, plan.seq))
        return plan

    def depth(self, event_id):
        return len(self._stacks.get(event_id, []))

    def replay(self, seqs):
        """Rebuild a rollback stack from recorded sequence identifiers."""
        rebuilt = {}
        for seq in seqs:
            rebuilt.setdefault("replay", []).append(Plan(seq, "", 0, 0, 0))
        return rebuilt
