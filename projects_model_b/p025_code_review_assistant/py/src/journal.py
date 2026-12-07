from registry import Registry


class JournalLog:
    def __init__(self):
        self.revision = 0
        self.snapshots = {0: Registry()}

    def commit(self, registry):
        if self.revision >= 1000000:
            raise ValueError("FULL")
        self.revision += 1
        self.snapshots[self.revision] = registry.clone()
        return self.revision

    def is_available(self, target):
        return target in self.snapshots and target < self.revision

    def restore(self, target):
        if not self.is_available(target):
            raise ValueError("REVISION")
        return self.snapshots[target].clone()

    def current_state(self):
        return self.snapshots[self.revision].clone()

    def depth(self):
        return len(self.snapshots)
