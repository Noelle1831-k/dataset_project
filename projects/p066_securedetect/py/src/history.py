"""Undo stack plus the append-only audit trail of every mutation."""

from parser import STATUS_ACTIVE


class History:
    def __init__(self):
        self.actions = []
        self.events = []

    def record(self, action, aid, payload):
        self.actions.append((action, aid, payload))
        self.events.append((action, aid))

    def depth(self):
        return len(self.actions)

    def undo(self, store):
        if not self.actions:
            return None
        action, aid, payload = self.actions.pop()
        if action == "ADD":
            store.remove(aid)
        elif action == "UPDATE":
            alert = store.get(aid)
            if alert is not None:
                alert.severity = payload[0]
                alert.score = payload[1]
        elif action == "MITIGATE":
            alert = store.get(aid)
            if alert is not None:
                alert.status = STATUS_ACTIVE
        elif action == "DEL":
            store.put(payload)
        return action, aid

    def event_count(self):
        return len(self.events)

    def log_lines(self):
        lines = ["LOG " + str(len(self.events))]
        seq = 0
        for action, aid in self.events:
            seq += 1
            lines.append("EVT " + str(seq) + " " + action + " " + aid)
        return lines
