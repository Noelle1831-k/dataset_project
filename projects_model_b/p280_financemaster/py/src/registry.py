"""Indexed action repository, lookup helpers and aggregate counters."""

from domain import STATUS_OK, STATUS_VOID, STATUS_LABELS


class Action:
    """One committed ledger entry; voided entries stay auditable."""

    __slots__ = ("id", "kind", "amount", "turn", "status")

    def __init__(self, action_id, kind, amount, turn):
        self.id = action_id
        self.kind = kind
        self.amount = amount
        self.turn = turn
        self.status = STATUS_OK

    def label(self):
        """Return the protocol status word for this entry."""
        return STATUS_LABELS[self.status]


class Registry:
    """Append-only repository with monotonic identifiers."""

    def __init__(self):
        self.items = []
        self.next_id = 1

    def add(self, kind, amount, turn):
        """Append a fresh action and return it."""
        action = Action(self.next_id, kind, amount, turn)
        self.next_id += 1
        self.items.append(action)
        return action

    def count(self):
        """Total stored entries, including voided ones."""
        return len(self.items)

    def active_count(self):
        """Number of entries that still affect the simulation."""
        return sum(1 for item in self.items if item.status == STATUS_OK)

    def find(self, action_id):
        """Look up a single action by identifier."""
        for item in self.items:
            if item.id == action_id:
                return item
        return None

    def active_items(self):
        """Return only entries whose effect is still live."""
        return [item for item in self.items if item.status == STATUS_OK]

    def active_total(self):
        """Sum of live amounts, used by the metrics rollup."""
        total = 0
        for item in self.items:
            if item.status == STATUS_OK:
                total += item.amount
        return total

    def void_last(self, count):
        """Void the newest `count` live entries; return how many were voided."""
        if count < 1:
            return -1
        indices = []
        for index in range(len(self.items) - 1, -1, -1):
            if self.items[index].status == STATUS_OK:
                indices.append(index)
                if len(indices) == count:
                    break
        if len(indices) < count:
            return -1
        for index in indices:
            self.items[index].status = STATUS_VOID
        return count
