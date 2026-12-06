"""Core portfolio container: project slots, budget pool and tick clock."""

MAX_PROJECTS = 200
MAX_HISTORY = 256
PROGRESS_MAX = 1000
PROGRESS_PER_UNIT = 3
SPEND_PER_UNIT = 2

STATUS_ACTIVE = 0
STATUS_DONE = 1
STATUS_LATE = 2
STATUS_NAMES = ("ACTIVE", "DONE", "LATE")


class State:
    """Whole engine state; snapshots are plain deep copies of this object."""

    def __init__(self):
        self.org_budget = 0
        self.tick = 0
        self.budget_used = 0
        self.initialized = False
        self.projects = []
        self.history = []

    def reset(self, org_budget):
        self.org_budget = org_budget
        self.tick = 0
        self.budget_used = 0
        self.initialized = True
        self.projects = []
        self.history = []

    def find(self, pid):
        """Look up a live project slot by identifier."""
        for proj in self.projects:
            if proj["active"] and proj["id"] == pid:
                return proj
        return None

    def live_count(self):
        count = 0
        for proj in self.projects:
            if proj["active"]:
                count += 1
        return count

    def slots_free(self):
        if len(self.projects) >= MAX_PROJECTS:
            return False
        return True


def make_project(pid, cost, deadline, priority):
    """Build a fresh zero-progress project record."""
    return {
        "id": pid,
        "cost": cost,
        "deadline": deadline,
        "priority": priority,
        "units": 0,
        "progress": 0,
        "spent": 0,
        "status": STATUS_ACTIVE,
        "active": True,
    }


def snapshot(state):
    """Capture an immutable copy of the mutable engine payload."""
    projects = []
    for proj in state.projects:
        projects.append(dict(proj))
    return {
        "tick": state.tick,
        "budget_used": state.budget_used,
        "projects": projects,
    }


def restore(state, snap):
    """Replay a captured payload back onto the live engine state."""
    state.tick = snap["tick"]
    state.budget_used = snap["budget_used"]
    state.projects = [dict(proj) for proj in snap["projects"]]
