"""Snapshot journal and LIFO replay for completion transactions."""
from domain import CompletionSnapshot, PENDING


class JournalLog:
    """Append-only log; rollback consumes the newest live entries."""

    def __init__(self, limit=1024):
        self.entries = []
        self.limit = limit

    def record(self, athlete, plan_id):
        """Capture pre-completion aggregates before mutation."""
        if len(self.entries) >= self.limit:
            return False
        snapshot = CompletionSnapshot(
            athlete_id=athlete.athlete_id,
            plan_id=plan_id,
            total=athlete.total,
            fatigue=athlete.fatigue,
            completed=athlete.completed,
        )
        self.entries.append(snapshot)
        return True

    def take_last(self, athlete_id, steps):
        """Mark and return up to `steps` newest snapshots for one athlete."""
        selected = []
        for snapshot in reversed(self.entries):
            if len(selected) >= steps:
                break
            if snapshot.athlete_id == athlete_id and not snapshot.used:
                snapshot.used = True
                selected.append(snapshot)
        return selected

    def live_count(self, athlete_id):
        """Report remaining replayable entries for diagnostics."""
        return sum(
            1 for item in self.entries
            if item.athlete_id == athlete_id and not item.used
        )


def replay_athlete(athlete, snapshots, repository):
    """Restore aggregates in newest-to-oldest order and reopen plans."""
    for snapshot in snapshots:
        athlete.total = snapshot.total
        athlete.fatigue = snapshot.fatigue
        athlete.completed = snapshot.completed
        plan = repository.get_plan(snapshot.plan_id)
        if plan is not None:
            plan.status = PENDING
            plan.score = 0
