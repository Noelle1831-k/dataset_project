"""Indexed feed repository with lookup helpers and aggregate counters."""


class Registry:
    """Dictionary-backed feed store keyed by camera id."""

    def __init__(self):
        self.feeds = {}

    def get(self, cam):
        """Look up a feed by id or return None."""
        return self.feeds.get(cam)

    def add(self, feed):
        """Insert a feed; return False when the id already exists."""
        if feed.cam in self.feeds:
            return False
        self.feeds[feed.cam] = feed
        return True

    def drop(self, cam):
        """Remove and return a feed, or None when absent."""
        return self.feeds.pop(cam, None)

    def reset(self):
        """Clear the store ahead of a journal replay."""
        self.feeds = {}

    def ordered(self):
        """All feeds sorted by ascending camera id."""
        return sorted(self.feeds.values(), key=lambda item: item.cam)

    def size(self):
        return len(self.feeds)

    def totals(self):
        """Sum count/dwell/motion across every registered feed."""
        count = 0
        dwell = 0
        motion = 0
        for feed in self.feeds.values():
            count += feed.count
            dwell += feed.dwell
            motion += feed.motion
        return (count, dwell, motion)
