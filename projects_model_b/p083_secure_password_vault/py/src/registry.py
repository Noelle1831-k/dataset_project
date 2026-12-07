"""Indexed credential repository and revision counter."""

from domain import Entry


class Registry:
    """Primary id-indexed storage; all mutation is explicit."""

    def __init__(self):
        self.entries = {}
        self.revision = 0

    def add(self, entry):
        self.entries[entry.ident] = entry

    def get(self, ident):
        return self.entries.get(ident)

    def contains(self, ident):
        return ident in self.entries

    def drop(self, ident):
        if ident in self.entries:
            del self.entries[ident]

    def replace(self, entry):
        self.entries[entry.ident] = entry

    def restore(self, entry):
        self.entries[entry.ident] = entry.copy()

    def bump(self):
        self.revision += 1
        return self.revision

    def all_entries(self):
        return list(self.entries.values())

    def count(self):
        return len(self.entries)

    def vault_count(self):
        return len({entry.vault for entry in self.entries.values()})

    def sorted_ids(self):
        return sorted(self.entries)
