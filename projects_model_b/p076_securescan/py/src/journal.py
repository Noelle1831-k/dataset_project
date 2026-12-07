"""Mutation journal: inverse snapshots and LIFO rollback replay."""
from domain import clone


class JournalLog:
    """Records the undo material for every successful mutation."""

    def __init__(self):
        self._entries = []

    def depth(self):
        return len(self._entries)

    def record_register(self, scan_id):
        self._entries.append(("REGISTER", scan_id, None))

    def record_update(self, scan_id, prev_risk, prev_status):
        self._entries.append(("UPDATE", scan_id, (prev_risk, prev_status)))

    def record_remove(self, entity):
        self._entries.append(("REMOVE", entity.scan_id, clone(entity)))

    def rollback(self, count, registry):
        """Undo the last `count` entries; caller has validated the depth."""
        restored = 0
        for _ in range(count):
            kind, scan_id, payload = self._entries.pop()
            if kind == "REGISTER":
                registry.remove(scan_id)
            elif kind == "UPDATE":
                entity = registry.get(scan_id)
                if entity is not None:
                    prev_risk, prev_status = payload
                    prior = clone(entity)
                    prior.risk = prev_risk
                    prior.status = prev_status
                    registry.replace(prior)
            elif kind == "REMOVE":
                registry.add(clone(payload))
            restored += 1
        return restored
