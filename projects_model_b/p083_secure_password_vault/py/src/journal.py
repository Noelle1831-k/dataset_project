"""Undo journal and reverse replay for vault mutations."""


class Journal:
    """Stores one reversible record per successful mutation."""

    def __init__(self):
        self.records = []

    def note_register(self, entry):
        self.records.append(("register", entry.copy()))

    def note_update(self, before):
        self.records.append(("update", before.copy()))

    def note_remove(self, before):
        self.records.append(("remove", before.copy()))

    def size(self):
        return len(self.records)

    def rollback(self, registry, steps):
        """Undo the newest records first and return how many applied."""
        applied = 0
        while applied < steps and self.records:
            kind, saved = self.records.pop()
            if kind == "register":
                registry.drop(saved.ident)
            elif kind == "update":
                registry.replace(saved.copy())
            else:
                registry.restore(saved)
            applied += 1
        return applied
