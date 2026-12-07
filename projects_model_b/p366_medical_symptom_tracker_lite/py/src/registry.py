"""Indexed entity repository with lookup helpers and counters."""

from domain import Entry, MAX_ENTRIES


class Registry:
    """Holds live entries plus a stable insertion sequence."""

    def __init__(self):
        self._entries = {}
        self._seq = {}
        self._next_seq = 1
        self.counters = {"log": 0, "update": 0, "remove": 0, "rollback": 0}

    def has(self, sid):
        """True when the identifier is currently stored."""
        return sid in self._entries

    def lookup(self, sid):
        """Return the stored entry or None."""
        return self._entries.get(sid)

    def seq_of(self, sid):
        """Insertion order of an identifier, or 0 when absent."""
        return self._seq.get(sid, 0)

    def size(self):
        """Number of live entries."""
        return len(self._entries)

    def full(self):
        """Capacity guard used by LOG."""
        return len(self._entries) >= MAX_ENTRIES

    def add(self, entry, seq=None):
        """Insert an entry; returns False when the id already exists."""
        if entry.sid in self._entries:
            return False
        if seq is None:
            seq = self._next_seq
            self._next_seq += 1
        else:
            self._next_seq = max(self._next_seq, seq + 1)
        self._entries[entry.sid] = entry
        self._seq[entry.sid] = seq
        self.counters["log"] += 1
        return True

    def replace(self, entry, seq=None):
        """Overwrite an existing entry, preserving its sequence."""
        if entry.sid not in self._entries:
            return False
        self._entries[entry.sid] = entry
        if seq is not None:
            self._seq[entry.sid] = seq
        self.counters["update"] += 1
        return True

    def remove(self, sid):
        """Delete an entry and return it, or None when missing."""
        entry = self._entries.pop(sid, None)
        if entry is None:
            return None
        self._seq.pop(sid, None)
        self.counters["remove"] += 1
        return entry

    def all_entries(self):
        """Snapshot list of live entries in insertion order."""
        ordered = sorted(self._seq.items(), key=lambda pair: pair[1])
        return [self._entries[sid] for sid, _ in ordered if sid in self._entries]

    def render_index(self):
        """Compact debug index used by metrics summaries."""
        return ["IDX %s %d" % (sid, seq) for sid, seq in sorted(self._seq.items())]
