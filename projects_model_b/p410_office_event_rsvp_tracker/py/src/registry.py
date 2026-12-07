"""Indexed event repository and lookup helpers."""

import domain


class Registry:
    """Owns the live event map and creation-order sequence."""

    def __init__(self):
        self.events = {}
        self.sequence = 0

    def next_sequence(self):
        self.sequence += 1
        return self.sequence

    def get(self, event_id):
        return self.events.get(event_id)

    def has(self, event_id):
        return event_id in self.events

    def create(self, event_id, capacity):
        if event_id in self.events:
            return "ERR EXISTS"
        event = domain.make_event(event_id, capacity, self.next_sequence())
        self.events[event_id] = event
        return None

    def put(self, event):
        """Restore a snapshot, preserving its original creation sequence."""
        self.events[event["id"]] = domain.clone_event(event)

    def remove(self, event_id):
        return self.events.pop(event_id, None)

    def all_events(self):
        return sorted(self.events.values(), key=lambda event: event["seq"])
