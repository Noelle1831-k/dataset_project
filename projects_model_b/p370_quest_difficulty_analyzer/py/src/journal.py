"""Transaction history and deterministic rollback replay."""

class JournalLog:
    """Append-only mutation log with inverse snapshot replay."""

    def __init__(self):
        self.transactions = []

    def record(self, kind, before, after):
        self.transactions.append({"kind": kind, "before": before, "after": after})

    def last(self, index):
        if index < 0 or index >= len(self.transactions):
            return None
        return self.transactions[index]

    def rollback(self, registry, count):
        """Undo at most count newest mutations and return replay count."""
        if not self.transactions:
            return 0
        steps = min(count, len(self.transactions))
        for transaction in reversed(self.transactions[-steps:]):
            kind = transaction["kind"]
            if kind == "register":
                qid = transaction["after"]["id"]
                if registry.find(qid) is not None:
                    registry.remove(qid)
            elif kind == "remove":
                registry.restore(transaction["before"])
            else:
                registry.restore(transaction["before"])
        del self.transactions[-steps:]
        return steps

    def size(self):
        return len(self.transactions)

    def clear(self):
        self.transactions.clear()
