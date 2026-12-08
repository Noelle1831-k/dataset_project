"""Indexed athlete and plan repository with aggregate counters."""
from domain import PENDING, COMPLETED


class Repository:
    """Dictionary-backed store; IDs are issued only after full validation."""

    def __init__(self):
        self.athletes = {}
        self.plans = {}
        self.next_plan = 1
        self.max_plans = 512

    def add_athlete(self, athlete):
        """Insert one unique profile and return False for a duplicate id."""
        if athlete.athlete_id in self.athletes:
            return False
        self.athletes[athlete.athlete_id] = athlete
        return True

    def get_athlete(self, athlete_id):
        """Look up a live athlete, or None."""
        return self.athletes.get(athlete_id)

    def issue_plan_id(self):
        """Reserve the next global four-digit plan identifier."""
        if len(self.plans) >= self.max_plans:
            return None
        plan_id = "P%04d" % self.next_plan
        self.next_plan += 1
        return plan_id

    def add_plan(self, plan):
        """Store a validated plan; duplicate ids are impossible."""
        self.plans[plan.plan_id] = plan

    def get_plan(self, plan_id):
        """Look up a plan, or None."""
        return self.plans.get(plan_id)

    def pending_count(self, athlete_id):
        """Count plans still awaiting a completion record."""
        return sum(
            1 for plan in self.plans.values()
            if plan.athlete_id == athlete_id and plan.status == PENDING
        )

    def completed_plans(self, athlete_id):
        """Return completed plans for the athlete in global creation order."""
        return [
            plan for plan in self.plans.values()
            if plan.athlete_id == athlete_id and plan.status == COMPLETED
        ]

    def all_athletes(self):
        """Snapshot the insertion-ordered athlete collection."""
        return list(self.athletes.values())
