"""Domain entities, status constants and assignment invariants."""

STATUS_OPEN = "OPEN"
STATUS_ACTIVE = "ACTIVE"
STATUS_COMPLETE = "COMPLETE"

SKILL_MIN, SKILL_MAX = 0, 100
CAPACITY_MIN, CAPACITY_MAX = 0, 80
EFFORT_MIN, EFFORT_MAX = 1, 40
PRIORITY_MIN, PRIORITY_MAX = 1, 5
PROGRESS_MAX = 100


class Employee:
    """An office employee with a skill grade and a workload ceiling."""

    def __init__(self, ident, name, skill, capacity):
        self.ident = ident
        self.name = name
        self.skill = skill
        self.capacity = capacity
        self.load = 0
        self.tasks = 0

    def remaining(self):
        """Capacity still available for new work."""
        return self.capacity - self.load

    def is_free(self):
        """True when the employee currently carries no active work."""
        return self.load == 0


class Task:
    """A unit of work moving through OPEN -> ACTIVE -> COMPLETE."""

    def __init__(self, ident, title, skill, effort, priority):
        self.ident = ident
        self.title = title
        self.skill = skill
        self.effort = effort
        self.priority = priority
        self.progress = 0
        self.status = STATUS_OPEN
        self.owner = None

    def is_open(self):
        """True when the task has never been assigned."""
        return self.status == STATUS_OPEN

    def is_active(self):
        """True when the task is assigned and still in flight."""
        return self.status == STATUS_ACTIVE

    def is_complete(self):
        """True when the task reached one hundred percent progress."""
        return self.status == STATUS_COMPLETE


def eligibility(employee, task):
    """Return a blocking error code, or None when the pairing is legal."""
    if employee.skill < task.skill:
        return "SKILL"
    if employee.load + task.effort > employee.capacity:
        return "CAPACITY"
    return None


def bind(employee, task):
    """Attach a task to an employee and update both counters."""
    task.owner = employee.ident
    task.status = STATUS_ACTIVE
    employee.load += task.effort
    employee.tasks += 1


def release(employee, task):
    """Detach a task and give its effort back to the employee."""
    task.owner = None
    employee.load -= task.effort
    if employee.tasks > 0:
        employee.tasks -= 1


def advance(task, delta):
    """Apply progress and return the resulting task status."""
    task.progress = min(PROGRESS_MAX, task.progress + delta)
    if task.progress >= PROGRESS_MAX:
        task.status = STATUS_COMPLETE
    return task.status
