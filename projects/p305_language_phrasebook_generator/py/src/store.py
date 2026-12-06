"""Phrase record container with id lookup, canonical ordering and capacity."""

from parser import CATEGORIES

MAX_PHRASES = 4096


class Record:
    def __init__(self, pid, cat, level, text, mastery):
        self.id = pid
        self.cat = cat
        self.level = level
        self.text = text
        self.mastery = mastery

    def image(self):
        return (self.id, self.cat, self.level, self.text, self.mastery)

    def cost(self):
        return self.level * 20 + len(self.text)

    def line(self):
        return "%s %s %d %d %s" % (self.id, self.cat, self.level, self.mastery, self.text)


class Store:
    def __init__(self):
        self.records = {}
        self.attempts = 0

    def size(self):
        return len(self.records)

    def full(self):
        return len(self.records) >= MAX_PHRASES

    def has(self, pid):
        return pid in self.records

    def get(self, pid):
        return self.records.get(pid)

    def put(self, pid, rec):
        self.records[pid] = rec

    def drop(self, pid):
        if pid in self.records:
            del self.records[pid]
            return True
        return False

    def ids_sorted(self):
        keys = []
        for pid in self.records:
            keys.append(pid)
        keys.sort()
        return keys

    def ranked(self):
        keys = self.ids_sorted()
        out = []
        for pid in keys:
            out.append(self.records[pid])
        return out

    def clear(self):
        self.records = {}
        self.attempts = 0
        return True


def make_record(pid, cat, level, text, mastery):
    return Record(pid, cat, level, text, mastery)


def restore(store, pid, image):
    if image is None:
        store.drop(pid)
        return
    rec = Record(image[0], image[1], image[2], image[3], image[4])
    store.put(pid, rec)
    return


def category_counts(store):
    counts = []
    index = 0
    while index < len(CATEGORIES):
        counts.append(0)
        index += 1
    for pid in store.ids_sorted():
        rec = store.get(pid)
        slot = CATEGORIES.index(rec.cat)
        counts[slot] += 1
    return counts
