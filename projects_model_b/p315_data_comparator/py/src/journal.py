"""Dataset-scoped transaction journal and inverse replay."""
from dataclasses import dataclass
from domain import encode_row


@dataclass(frozen=True)
class JournalEntry:
    """The prior state of one row at the moment a mutation happened."""
    row_id: str
    existed: bool
    old_values: tuple


class JournalLog:
    """A stack per dataset so rollback cannot cross dataset boundaries."""

    def __init__(self):
        self.stacks = {}
        self.records = 0

    def record(self, dataset_id, row_id, existed, old_values):
        entry = JournalEntry(row_id, existed, tuple(old_values))
        self.stacks.setdefault(dataset_id, []).append(entry)
        self.records += 1
        return entry

    def count(self, dataset_id):
        return len(self.stacks.get(dataset_id, []))

    def undo(self, dataset, steps):
        stack = self.stacks.get(dataset.ident, [])
        applied = 0
        while applied < steps and stack:
            entry = stack.pop()
            self.records -= 1
            if entry.existed:
                dataset.rows[entry.row_id] = list(entry.old_values)
            else:
                dataset.rows.pop(entry.row_id, None)
            applied += 1
        return applied

    def describe(self, dataset_id):
        return f"journal={dataset_id} entries={self.count(dataset_id)}"

    def render_entry(self, dataset_id, index):
        stack = self.stacks.get(dataset_id, [])
        if index < 0 or index >= len(stack):
            return None
        entry = stack[index]
        return f"{entry.row_id} existed={int(entry.existed)} old={encode_row(entry.old_values)}"
