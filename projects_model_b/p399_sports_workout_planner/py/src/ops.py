"""Stateful workout operations, capacity policy and strain alerts."""
from domain import create_plan, create_session

ALERT_STRAIN = 6000


class OperationEngine:
    """Executes mutations against a registry and transaction journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, plan_id, sport, goal, weeks, weekly):
        """Create a plan and emit its canonical creation receipt."""
        if self.registry.get(plan_id) is not None:
            return ["ERR DUP_ID"]
        plan = create_plan(plan_id, sport, goal, weeks, weekly)
        if not self.journal.record("PLAN", plan_id):
            return ["ERR JOURNAL_FULL"]
        self.registry.add(plan)
        return [
            f"OK PLAN id={plan_id} sport={sport} goal={goal} weeks={weeks} "
            f"weekly={weekly} capacity={plan.capacity()}"
        ]

    def log(self, plan_id, sets, reps, load, rpe):
        """Append one session and evaluate the high-strain policy."""
        plan = self.registry.get(plan_id)
        if plan is None:
            return ["ERR NOT_FOUND"]
        if len(plan.sessions) >= plan.capacity():
            return ["ERR CAPACITY"]
        if not self.journal.record("LOG", plan_id):
            return ["ERR JOURNAL_FULL"]
        session = create_session(len(plan.sessions) + 1, sets, reps, load, rpe)
        plan.sessions.append(session)
        total = sum(item.strain for item in plan.sessions)
        lines = [
            f"OK LOG id={plan_id} seq={session.seq} volume={session.volume} "
            f"strain={session.strain} total={total}"
        ]
        if session.strain >= ALERT_STRAIN:
            lines.append(
                f"ALERT HIGH_STRAIN id={plan_id} strain={session.strain}"
            )
        return lines

    def adjust(self, plan_id, weekly, goal):
        """Change weekly target and goal while preserving plan capacity."""
        plan = self.registry.get(plan_id)
        if plan is None:
            return ["ERR NOT_FOUND"]
        new_capacity = plan.weeks * weekly
        if new_capacity < len(plan.sessions):
            return ["ERR CAPACITY"]
        if not self.journal.record(
            "ADJUST", plan_id, plan.weekly, plan.goal
        ):
            return ["ERR JOURNAL_FULL"]
        plan.weekly = weekly
        plan.goal = goal
        return [
            f"OK ADJUST id={plan_id} weekly={weekly} goal={goal} "
            f"capacity={new_capacity}"
        ]
