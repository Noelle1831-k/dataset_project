"""Indexed chord-event repository with snapshot support."""


class Registry:
    """Maintains unique events keyed by integer ID."""

    def __init__(self):
        self._events = {}

    def contains(self, event_id):
        """Return whether an ID is currently registered."""
        return event_id in self._events

    def get(self, event_id):
        """Look up one event, or None when absent."""
        return self._events.get(event_id)

    def add(self, event):
        """Insert a new event."""
        self._events[event.id] = event

    def replace(self, event):
        """Replace an existing event with the same ID."""
        self._events[event.id] = event

    def remove(self, event_id):
        """Delete an event and return it, or None when absent."""
        return self._events.pop(event_id, None)

    def ordered(self):
        """Return events sorted by ascending ID."""
        return sorted(self._events.values(), key=lambda event: event.id)

    def count(self):
        """Number of registered events."""
        return len(self._events)

    def total_beats(self):
        """Sum of beats over the current track."""
        total = 0
        for event in self._events.values():
            total += event.beats
        return total

    def snapshot(self):
        """Capture an independent mapping for journal replay."""
        return dict(self._events)

    def restore(self, snapshot):
        """Replace all state from a previously captured snapshot."""
        self._events = dict(snapshot)
