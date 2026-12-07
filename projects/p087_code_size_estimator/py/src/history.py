"""Undo/redo frame stack plus eager batch transaction handling."""


class History:
    def __init__(self):
        self.frames = []
        self.pos = 0
        self.last = "NONE"
        self.batch_active = False
        self.batch_before = None
        self.batch_ops = 0

    def record(self, label, before, after):
        del self.frames[self.pos:]
        self.frames.append({"label": label, "before": before, "after": after})
        self.pos = len(self.frames)
        self.last = label

    def begin(self, store):
        if self.batch_active:
            return False
        self.batch_before = store.snapshot()
        self.batch_active = True
        self.batch_ops = 0
        return True

    def note_batch(self):
        if self.batch_active:
            self.batch_ops += 1

    def commit(self, store):
        if not self.batch_active:
            return None
        before = self.batch_before
        count = self.batch_ops
        self.batch_active = False
        self.batch_before = None
        self.batch_ops = 0
        self.record("BATCH", before, store.snapshot())
        return count

    def rollback(self, store):
        if not self.batch_active:
            return None
        count = self.batch_ops
        store.restore(self.batch_before)
        self.batch_active = False
        self.batch_before = None
        self.batch_ops = 0
        return count

    def undo(self, store, n):
        count = 0
        while n > 0 and self.pos > 0:
            self.pos -= 1
            frame = self.frames[self.pos]
            store.restore(frame["before"])
            count += 1
            n -= 1
        return count

    def redo(self, store, n):
        count = 0
        while n > 0 and self.pos < len(self.frames):
            frame = self.frames[self.pos]
            store.restore(frame["after"])
            self.pos += 1
            count += 1
            n -= 1
        return count

    def status(self):
        return self.pos, len(self.frames) - self.pos, self.last
