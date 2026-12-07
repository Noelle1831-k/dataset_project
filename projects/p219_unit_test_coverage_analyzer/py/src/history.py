"""Undo journal: bounded inverse-record stack and rollback replay."""

JOURNAL_LIMIT = 8192


class Journal:
    """Stores the inverse operation of every successful mutation."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.limit = limit
        self.entries = []

    def push(self, kind, target, fid, lo, hi):
        if len(self.entries) >= self.limit:
            del self.entries[0]
        self.entries.append((kind, target, fid, lo, hi))

    def pop(self):
        return self.entries.pop()

    def size(self):
        return len(self.entries)


def undo(store, journal):
    """UNDO — revert the newest mutation, refusing targets that are in use."""
    if not journal.entries:
        return "ERR NOHIST"
    kind, target, fid, lo, hi = journal.entries[-1]
    if kind == "FILE":
        if store.has_tests(target):
            return "ERR BUSY"
        store.remove_file(target)
        journal.pop()
        return "OK UNDO FILE %s" % target
    if kind == "TEST":
        removed = store.remove_test(target)
        if removed is None:
            return "ERR BUSY"
        journal.pop()
        return "OK UNDO TEST %s" % target
    if store.get_test(target) is not None:
        return "ERR BUSY"
    if store.get_file(fid) is None:
        return "ERR NOENT"
    store.restore_test(target, fid, lo, hi)
    journal.pop()
    return "OK UNDO DROP %s" % target
