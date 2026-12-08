"""Indexed task repository and dependency-graph helpers."""

from domain import DomainError, ERR_CONFLICT, ERR_LIMIT, ERR_NOT_FOUND, MAX_TASKS


class Registry:
    """Ordered id-to-task repository with graph integrity checks."""

    def __init__(self):
        self.tasks = {}

    def clear(self):
        """Drop every task."""
        self.tasks = {}

    def get(self, ident):
        """Look up a task by canonical id."""
        return self.tasks.get(ident)

    def require(self, ident):
        """Return a task or raise the stable not-found code."""
        task = self.get(ident)
        if task is None:
            raise DomainError(ERR_NOT_FOUND)
        return task

    def insert(self, task):
        """Insert a new task after capacity and conflict checks."""
        if task.ident in self.tasks:
            raise DomainError(ERR_CONFLICT)
        if len(self.tasks) >= MAX_TASKS:
            raise DomainError(ERR_LIMIT)
        self.tasks[task.ident] = task

    def replace(self, task):
        """Replace an existing task without changing repository order."""
        if task.ident not in self.tasks:
            raise DomainError(ERR_NOT_FOUND)
        self.tasks[task.ident] = task

    def remove(self, ident):
        """Remove a task and detach all inferred incoming edges."""
        task = self.require(ident)
        del self.tasks[ident]
        detached = 0
        for other in self.tasks.values():
            if ident in other.deps:
                other.deps = [dep for dep in other.deps if dep != ident]
                detached += 1
        return task, detached

    def all_tasks(self):
        """Return shallow task references in repository order."""
        return list(self.tasks.values())

    def ids(self):
        """Return the current id set."""
        return list(self.tasks.keys())

    def missing_deps(self, deps):
        """Report references that are not currently indexed."""
        return [dep for dep in deps if dep not in self.tasks]


def creates_cycle(tasks, ident, deps):
    """Check whether proposed outgoing dependency edges close a cycle."""
    graph = {task.ident: task.deps for task in tasks}
    graph[ident] = list(deps)
    stack = list(deps)
    seen = set()
    while stack:
        node = stack.pop()
        if node == ident:
            return True
        if node in seen:
            continue
        seen.add(node)
        stack.extend(graph.get(node, []))
    return False


def restore_registry(registry, tasks):
    """Rebuild an indexed repository from cloned snapshot entities."""
    registry.clear()
    for task in tasks:
        registry.tasks[task.ident] = task
