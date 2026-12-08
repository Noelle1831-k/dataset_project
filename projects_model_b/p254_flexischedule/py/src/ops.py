"""Stateful scheduling operations and earliest-fit allocation policy."""

from domain import overlaps


def ok(line):
    return {"ok": True, "lines": [line]}


def err(code):
    return {"ok": False, "lines": ["ERR " + code]}


class OperationEngine:
    """Applies register/update/remove transactions against a repository."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def find_slot(self, task, ignore_id=None):
        """Scan committed intervals and return the earliest legal start."""
        busy = []
        for other in self.registry.active_tasks():
            if other.id == ignore_id or other.slot_start < 0:
                continue
            if overlaps(task.window_start, task.window_end, other.slot_start, other.slot_end):
                busy.append((other.slot_start, other.slot_end))
        cursor = task.window_start
        limit = task.window_end - task.duration
        for start, end in sorted(busy):
            if end <= cursor:
                continue
            if start > cursor and cursor <= limit and cursor + task.duration <= start:
                return cursor
            if end > cursor:
                cursor = end
        return cursor if cursor <= limit else None

    def register(self, task):
        if self.registry.has(task.id):
            return err("E_DUP")
        slot = self.find_slot(task)
        if slot is None:
            return err("E_FULL")
        before = self.registry.snapshot()
        task.slot_start = slot
        self.registry.add(task)
        self.journal.record(before)
        return ok("OK REGISTER id=%d slot=%d-%d status=%s" %
                  (task.id, task.slot_start, task.slot_end, task.status))

    def update(self, task_id, changes):
        old = self.registry.get(task_id)
        if old is None:
            return err("E_NOTFOUND")
        candidate = old.clone()
        if "title" in changes:
            candidate.title = changes["title"]
        if "priority" in changes:
            candidate.priority = changes["priority"]
        if "duration" in changes:
            candidate.duration = changes["duration"]
        if "window" in changes:
            candidate.window_start, candidate.window_end = changes["window"]
        if "category" in changes:
            candidate.category = changes["category"]
        if "status" in changes:
            candidate.status = changes["status"]
        if candidate.duration > candidate.window_end - candidate.window_start:
            return err("E_VALUE")
        if any(key in changes for key in ("duration", "window", "status")):
            slot = self.find_slot(candidate, task_id)
            if slot is None:
                return err("E_FULL")
            candidate.slot_start = slot
        before = self.registry.snapshot()
        self.registry.replace(candidate)
        self.journal.record(before)
        return ok("OK UPDATE id=%d slot=%d-%d status=%s" %
                  (task_id, candidate.slot_start, candidate.slot_end, candidate.status))

    def remove(self, task_id):
        if not self.registry.has(task_id):
            return err("E_NOTFOUND")
        before = self.registry.snapshot()
        self.registry.remove(task_id)
        self.journal.record(before)
        return ok("OK REMOVE id=%d remaining=%d" % (task_id, self.registry.size()))
