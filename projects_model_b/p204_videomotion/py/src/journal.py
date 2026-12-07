"""Transaction journal: inverse-operation recording and rollback replay."""

MAX_DEPTH = 128


class JournalLog:
    """Bounded stack of inverse operations for the latest mutations."""

    def __init__(self):
        self.entries = []

    def record_add(self, clip_id):
        """An ADD is undone by deleting the freshly registered clip."""
        self.push({"kind": "ADD", "clip": clip_id, "frame": -1, "prev": None})

    def record_mark(self, clip_id, frame, prev):
        """A MARK is undone by restoring the previous sample or clearing it."""
        self.push({"kind": "MARK", "clip": clip_id, "frame": frame, "prev": prev})

    def push(self, entry):
        """Append an entry, discarding the oldest one beyond the depth cap."""
        if len(self.entries) >= MAX_DEPTH:
            self.entries.pop(0)
        self.entries.append(entry)

    def depth(self):
        """Number of replayable mutations."""
        return len(self.entries)

    def empty(self):
        """True when no mutation can be rolled back."""
        return len(self.entries) == 0

    def peek(self):
        """Most recent entry without consuming it."""
        return self.entries[-1] if self.entries else None

    def replay_last(self, registry):
        """Consume the newest entry and apply its inverse to the registry."""
        if not self.entries:
            return None
        entry = self.entries.pop()
        clip = registry.get(entry["clip"])
        if entry["kind"] == "ADD":
            registry.remove(entry["clip"])
        elif clip is not None:
            if entry["prev"] is None:
                clip.clear_mark(entry["frame"])
            else:
                clip.apply_mark(entry["frame"], entry["prev"])
        registry.note("rollbacks")
        return entry
