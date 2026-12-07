"""Transaction history and inverse-operation rollback support."""

from domain import copy_entity


class JournalLog:
    """A bounded linear log of accepted catalog mutations."""

    def __init__(self, limit=1024):
        self.entries = []
        self.limit = limit

    def record_add(self, entity):
        """Record a registration whose inverse is deletion."""
        self._push({"action": "add", "after": copy_entity(entity)})

    def record_update(self, before, after):
        """Record both snapshots of an in-place replacement."""
        self._push({
            "action": "update",
            "before": copy_entity(before),
            "after": copy_entity(after),
        })

    def record_remove(self, entity):
        """Record a deletion whose inverse is re-insertion."""
        self._push({"action": "remove", "before": copy_entity(entity)})

    def _push(self, entry):
        if len(self.entries) >= self.limit:
            raise RuntimeError("journal full")
        self.entries.append(entry)

    def __len__(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo the latest steps and return the number actually restored."""
        done = 0
        while done < steps and self.entries:
            entry = self.entries.pop()
            if entry["action"] == "add":
                registry.remove(entry["after"].ident)
            elif entry["action"] == "remove":
                registry.add(entry["before"])
            else:
                registry.replace(entry["before"])
            done += 1
        return done
