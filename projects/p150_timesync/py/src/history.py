"""Undo stack storing inverse actions for every state transition."""

OP_DELETE = 0
OP_RESTORE = 1


class History:
    def __init__(self):
        self.records = []
        self.undo_count = 0

    def clear(self):
        self.records = []
        self.undo_count = 0

    def depth(self):
        return len(self.records)

    def can_undo(self):
        return len(self.records) > 0

    def record_add(self, tid):
        self.records.append((OP_DELETE, tid, None))

    def record_update(self, old_task):
        self.records.append((OP_RESTORE, old_task.tid, old_task))

    def record_delete(self, task):
        self.records.append((OP_RESTORE, task.tid, task))

    def undo(self, st):
        if not self.records:
            return False
        op, tid, task = self.records.pop()
        if op == OP_DELETE:
            if st.exists(tid):
                st.remove(tid)
        else:
            if task is not None:
                st.insert(task)
        self.undo_count += 1
        return True
