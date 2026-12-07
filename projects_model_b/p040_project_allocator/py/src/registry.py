"""Indexed repositories for the single active project."""
from domain import State, STATUS_DONE, task_status


class Registry:
    """Owns the mutable state and exposes lookup plus aggregate counters."""

    def __init__(self):
        self.state = State()

    def has_project(self):
        return self.state.project is not None

    def reset(self, project):
        """Install a fresh project and clear both registries."""
        self.state = State(project=project)

    def replace(self, state):
        self.state = state

    def role(self, name):
        return self.state.roles.get(name)

    def task(self, tid):
        return self.state.tasks.get(tid)

    def add_role(self, role):
        self.state.roles[role.name] = role

    def add_task(self, task):
        self.state.tasks[task.tid] = task

    def counts(self):
        """Return task totals and the four derived status buckets."""
        total = len(self.state.tasks)
        done = 0
        blocked = 0
        late = 0
        active = 0
        elapsed = self.state.project.elapsed
        deadline = self.state.project.deadline
        for task in self.state.tasks.values():
            status = task_status(task, self.state.tasks, elapsed, deadline)
            if status == STATUS_DONE:
                done += 1
            elif status == "blocked":
                blocked += 1
            elif status == "late":
                late += 1
            else:
                active += 1
        return {"total": total, "done": done, "blocked": blocked,
                "late": late, "active": active}
