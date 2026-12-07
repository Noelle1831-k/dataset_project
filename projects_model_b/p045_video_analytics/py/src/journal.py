"""Transaction log with snapshot replay for deterministic rollback."""

JOP_REGISTER = "register"
JOP_UPDATE = "update"
JOP_REMOVE = "remove"
JOP_INGEST = "ingest"
JOURNAL_LIMIT = 8192


class Entry:
    """One immutable mutation record; every field defaults to neutral."""

    __slots__ = ("op", "cam", "zone", "fps", "conf", "obs",
                 "cls", "count", "dwell", "motion")

    def __init__(self, op, cam, zone="", fps=0, conf=0, obs=0,
                 cls="", count=0, dwell=0, motion=0):
        self.op = op
        self.cam = cam
        self.zone = zone
        self.fps = fps
        self.conf = conf
        self.obs = obs
        self.cls = cls
        self.count = count
        self.dwell = dwell
        self.motion = motion


class JournalLog:
    """Append-only mutation history supporting truncation and full replay."""

    def __init__(self, limit=JOURNAL_LIMIT):
        self.entries = []
        self.limit = limit

    def record(self, entry):
        """Append a record unless the log is saturated."""
        if len(self.entries) >= self.limit:
            return False
        self.entries.append(entry)
        return True

    def available(self):
        return len(self.entries)

    def drop_last(self, n):
        """Discard the newest n records in place."""
        if n <= 0 or n > len(self.entries):
            return False
        del self.entries[len(self.entries) - n:]
        return True

    def replay(self, registry, apply_record):
        """Rebuild state from scratch by applying every surviving record."""
        registry.reset()
        applied = 0
        for entry in self.entries:
            apply_record(registry, entry)
            applied += 1
        return applied
