"""Project Allocator entities, status constants and invariant builders."""
from dataclasses import dataclass

STATUS_ACTIVE = "active"
STATUS_BLOCKED = "blocked"
STATUS_DONE = "done"
STATUS_LATE = "late"
STATUS_ALL = "all"


@dataclass
class Project:
    budget: int
    deadline: int
    elapsed: int = 0
    spent: int = 0


@dataclass
class Role:
    name: str
    skill: int
    rate: int
    worked: int = 0


@dataclass
class Task:
    tid: str
    role: str
    effort: int
    priority: int
    dep: str
    remaining: int
    done: bool = False
    done_at: int = -1


@dataclass
class State:
    project: object = None
    roles: dict = None
    tasks: dict = None

    def __post_init__(self):
        if self.roles is None:
            self.roles = {}
        if self.tasks is None:
            self.tasks = {}


def build_project(budget, deadline):
    """Build a project after the lexer has checked integer bounds."""
    return Project(budget=budget, deadline=deadline)


def build_role(name, skill, rate):
    """Build a staff role after all field checks succeed."""
    return Role(name=name, skill=skill, rate=rate)


def build_task(tid, role, effort, priority, dep):
    """Build a task with a normalized optional dependency marker."""
    return Task(tid, role, effort, priority, dep, effort)


def task_status(task, tasks, elapsed, deadline):
    """Derive one of done/blocked/late/active without mutating the task."""
    if task.done:
        return STATUS_DONE
    if task.dep and task.dep not in tasks:
        return STATUS_BLOCKED
    if task.dep and not tasks[task.dep].done:
        return STATUS_BLOCKED
    if elapsed >= deadline:
        return STATUS_LATE
    return STATUS_ACTIVE


def dependency_ready(task, tasks):
    """True when a task may receive work on the current tick."""
    return task.dep == "" or tasks[task.dep].done


def valid_status(value):
    return value in (STATUS_ALL, STATUS_ACTIVE, STATUS_BLOCKED,
                     STATUS_DONE, STATUS_LATE)
