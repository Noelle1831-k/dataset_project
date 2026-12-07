"""Undo journal: bounded stack of inverse state records."""

MAX_HISTORY = 200


def make_record(kind, acc_id, existed, account):
    """Capture the state of an account before a mutation is applied."""
    prior = None
    if account is not None:
        prior = {
            "id": account["id"],
            "name": account["name"],
            "balance": account["balance"],
            "target": account["target"],
        }
    return {"kind": kind, "id": acc_id, "existed": existed, "account": prior}


class History:
    """FIFO-trimmed LIFO journal of reversible operations."""

    def __init__(self):
        self.records = []

    def depth(self):
        return len(self.records)

    def push(self, record):
        self.records.append(record)
        if len(self.records) > MAX_HISTORY:
            self.records.pop(0)

    def pop(self):
        if len(self.records) == 0:
            return None
        return self.records.pop()

    def clear(self):
        while len(self.records) > 0:
            self.records.pop()
