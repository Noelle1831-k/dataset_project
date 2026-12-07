"""Domain entities, constants and workload invariant helpers."""

from dataclasses import dataclass

STATUS_OPEN = "OPEN"
STATUS_DONE = "DONE"
DEFAULT_PRIORITY = 1
CAPACITY_LIMIT = 1000
SKILL_LIMIT = 100


@dataclass
class Employee:
    """An office employee with explicit capacity and expertise."""

    emp_id: str
    name: str
    capacity: int
    skill: int

    def has_room(self, current_load, effort):
        """Return whether the proposed open effort stays within capacity."""
        return current_load + effort <= self.capacity


@dataclass
class Task:
    """A unit of work assigned to one employee."""

    task_id: str
    emp_id: str
    effort: int
    priority: int
    status: str = STATUS_OPEN

    def is_open(self):
        """Report whether the task still contributes to the active load."""
        return self.status == STATUS_OPEN


def build_employee(emp_id, name, capacity, skill):
    """Create an employee after the lexer has checked scalar bounds."""
    return Employee(emp_id, name, capacity, skill)


def build_task(task_id, emp_id, effort, priority):
    """Create an OPEN task with a validated priority."""
    if priority < 1 or priority > 5:
        raise ValueError("priority")
    return Task(task_id, emp_id, effort, priority)


def active_effort(tasks):
    """Sum the effort of open tasks only."""
    total = 0
    for task in tasks:
        if task.is_open():
            total += task.effort
    return total


def utilization(load, capacity):
    """Compute non-negative basis-point utilization with floor division."""
    if capacity <= 0:
        return 0
    return (load * 10000) // capacity
