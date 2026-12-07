"""Progression containers, id ordering and capacity invariants."""

MAX_PROGS = 64
MAX_CHORDS = 32


class Store:
    """Flat dictionary of progressions with deterministic id ordering."""

    def __init__(self):
        self.progs = {}

    def count(self):
        return len(self.progs)

    def exists(self, pid):
        return pid in self.progs

    def get(self, pid):
        return self.progs.get(pid)

    def create(self, pid, key, mode, chords):
        self.progs[pid] = {
            "id": pid,
            "key": key,
            "mode": mode,
            "chords": list(chords),
        }

    def set_chords(self, pid, chords):
        prog = self.progs.get(pid)
        if prog is None:
            return False
        prog["chords"] = list(chords)
        return True

    def remove(self, pid):
        if pid not in self.progs:
            return False
        del self.progs[pid]
        return True

    def ids(self):
        return sorted(self.progs.keys())

    def total_chords(self):
        total = 0
        for pid in self.ids():
            total += len(self.progs[pid]["chords"])
        return total

    def longest(self):
        best = 0
        for pid in self.ids():
            n = len(self.progs[pid]["chords"])
            if n > best:
                best = n
        return best

    def snapshot(self, pid):
        prog = self.progs.get(pid)
        if prog is None:
            return None
        return list(prog["chords"])
