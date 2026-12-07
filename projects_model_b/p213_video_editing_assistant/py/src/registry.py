"""Indexed clip repository with aggregate counters."""


class ClipRegistry:
    """Insertion-ordered identifier index for clips."""

    def __init__(self):
        self.items = {}
        self.add_count = 0
        self.update_count = 0
        self.remove_count = 0

    def has(self, cid):
        """Return whether an identifier exists."""
        return cid in self.items

    def add(self, clip):
        """Insert a new clip and count the mutation."""
        self.items[clip["id"]] = clip
        self.add_count += 1

    def get(self, cid):
        """Return a clip or None."""
        return self.items.get(cid)

    def replace(self, clip):
        """Replace an existing clip in place."""
        self.items[clip["id"]] = clip
        self.update_count += 1

    def drop(self, cid):
        """Delete one clip if present."""
        if cid in self.items:
            del self.items[cid]
            self.remove_count += 1
            return True
        return False

    def all(self):
        """Return clips in stable insertion order."""
        return list(self.items.values())

    def snapshot(self):
        """Create a detached copy suitable for journal replay."""
        return [dict(clip) for clip in self.items.values()]

    def restore(self, snapshot):
        """Replace current state from a journal snapshot."""
        self.items = {clip["id"]: dict(clip) for clip in snapshot}

    def size(self):
        """Current number of clips."""
        return len(self.items)
