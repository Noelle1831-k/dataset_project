"""Undo journal: bounded action records and inverse replay."""
from store import Vault

HISTORY_CAP = 64


class History:
    __slots__ = ("records",)

    def __init__(self):
        self.records = []

    def record(self, entry):
        self.records.append(entry)
        while len(self.records) > HISTORY_CAP:
            self.records.pop(0)

    def pop(self):
        if not self.records:
            return None
        return self.records.pop()

    def depth(self):
        return len(self.records)

    def empty(self):
        if not self.records:
            return True
        return False


def undo_last(vault, history):
    """Apply the inverse of the newest mutation; returns report lines."""
    entry = history.pop()
    if entry is None:
        return ["UNDO empty"]
    op = entry[0]
    vid = entry[1]
    vol = vault.find(vid)
    if vol is None:
        return ["UNDO failed"]
    if op == "CREATE":
        vault.remove(vid)
        return ["UNDO ok"]
    if op == "BACKUP" or op == "SNAP":
        sid = entry[2]
        vol.truncate(sid)
        return ["UNDO ok"]
    return ["UNDO failed"]
