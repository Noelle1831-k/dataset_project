"""Core entity containers, lookup helpers and whole-state snapshots."""

VERS_CAP = 8
UNDO_CAP = 32
MAX_NOTES = 512
MAX_DEVICES = 128


class Note:
    """One notebook entry with an append-only (bounded) body history."""

    def __init__(self, nid, title, body, tag, stamp):
        self.id = nid
        self.title = title
        self.body = body
        self.tag = tag
        self.rev = 1
        self.mod_seq = stamp
        self.versions = [(1, body)]
        self.vnext = 2

    def record(self, body):
        """Append body to the version trail, evicting the oldest past the cap."""
        self.versions.append((self.vnext, body))
        self.vnext += 1
        while len(self.versions) > VERS_CAP:
            self.versions.pop(0)

    def find_version(self, seq):
        """Look up an archived body by its sequence number; None when absent."""
        for entry in self.versions:
            if entry[0] == seq:
                return entry[1]
        return None

    def clone(self):
        copy = Note(self.id, self.title, self.body, self.tag, self.mod_seq)
        copy.rev = self.rev
        copy.versions = [(seq, body) for seq, body in self.versions]
        copy.vnext = self.vnext
        return copy


class Store:
    """Live notebook state: notes, device cursors, global stamps and counters."""

    def __init__(self):
        self.notes = {}
        self.devices = {}
        self.seq = 0
        self.counters = {
            "create": 0,
            "edit": 0,
            "tag": 0,
            "del": 0,
            "restore": 0,
            "sync": 0,
            "synced": 0,
        }

    def next_seq(self):
        self.seq += 1
        return self.seq

    def get(self, nid):
        return self.notes.get(nid)

    def put(self, note):
        self.notes[note.id] = note

    def remove(self, nid):
        if nid in self.notes:
            del self.notes[nid]
            return True
        return False

    def live_count(self):
        return len(self.notes)

    def bump(self, key, amount):
        self.counters[key] = self.counters.get(key, 0) + amount

    def snapshot(self):
        """Deep copy sufficient for a later UNDO replay."""
        return {
            "notes": {key: note.clone() for key, note in self.notes.items()},
            "devices": dict(self.devices),
            "seq": self.seq,
            "counters": dict(self.counters),
        }

    def restore_snapshot(self, snap):
        self.notes = {key: note.clone() for key, note in snap["notes"].items()}
        self.devices = dict(snap["devices"])
        self.seq = snap["seq"]
        self.counters = dict(snap["counters"])


def find_note(store, nid):
    """Explicit lookup used by command handlers before mutating."""
    if nid is None:
        return None
    return store.notes.get(nid, None)
