"""Transaction journal with snapshot recording and deterministic replay."""

from domain import clone_profile


class JournalLog:
    """A LIFO history of inverse snapshots for successful mutations."""

    def __init__(self):
        self.entries = []

    def record_profile(self, profile, user):
        """Record a profile before replacement or creation."""
        self.entries.append({
            "kind": "profile",
            "user": user,
            "value": clone_profile(profile),
        })
        return self.entries[-1]

    def record_library(self, count):
        """Record the exercise-library length before an append."""
        self.entries.append({"kind": "library", "count": count})
        return self.entries[-1]

    def depth(self):
        """Return the number of undo records currently retained."""
        return len(self.entries)

    def rollback(self, registry, steps):
        """Replay inverse snapshots for min(steps, depth) mutations."""
        restored = 0
        while restored < steps and self.entries:
            entry = self.entries.pop()
            if entry["kind"] == "library":
                registry.truncate_exercises(entry["count"])
            elif entry["kind"] == "profile":
                if entry["value"] is None:
                    registry.remove_profile(entry["user"])
                else:
                    registry.upsert_profile(clone_profile(entry["value"]))
            restored += 1
        return restored
