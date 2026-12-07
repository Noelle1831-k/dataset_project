"""State-changing RSVP operations and capacity policy."""

import domain


class OperationEngine:
    """Applies validated domain mutations and returns pre-change snapshots."""

    def __init__(self, registry):
        self.registry = registry

    def create_event(self, event_id, capacity):
        code = self.registry.create(event_id, capacity)
        return code, None

    def apply_rsvp(self, event_id, guest, status):
        event = self.registry.get(event_id)
        if event is None:
            return "ERR NOT_FOUND", None
        snapshot = domain.clone_event(event)
        previous = event["guests"].get(guest)
        if status == "yes" and previous != "yes" and domain.confirmed_full(event):
            return "ERR FULL", None
        event["guests"][guest] = status
        return None, snapshot

    def cancel_rsvp(self, event_id, guest):
        event = self.registry.get(event_id)
        if event is None:
            return "ERR NOT_FOUND", None
        if guest not in event["guests"]:
            return "ERR NOT_FOUND", None
        snapshot = domain.clone_event(event)
        del event["guests"][guest]
        return None, snapshot
