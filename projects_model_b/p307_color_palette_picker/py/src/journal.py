"""Mutation history journal supporting bounded multi-step rollback."""


class JournalLog:
    """Per-project stacks of pre-mutation snapshots."""

    def __init__(self):
        self.histories = {}
        self.pushes = 0

    def ensure(self, project_id):
        """Create an empty history when a project is first registered."""
        self.histories.setdefault(project_id, [])

    def push(self, project_id, pairs):
        """Record the state immediately before a successful mutation."""
        self.ensure(project_id)
        self.histories[project_id].append(list(pairs))
        self.pushes += 1
        return len(self.histories[project_id])

    def depth(self, project_id):
        """Return how many rollback steps are currently available."""
        return len(self.histories.get(project_id, []))

    def rewind(self, project_id, steps):
        """Pop up to `steps` snapshots and return the restore target."""
        history = self.histories.setdefault(project_id, [])
        if steps <= 0:
            return None, len(history)
        if steps >= len(history):
            history.clear()
            return [], 0
        target = None
        for _ in range(steps):
            target = history.pop()
        return target, len(history)

    def clear(self, project_id):
        """Drop history, used only when a project is recreated."""
        self.histories[project_id] = []
