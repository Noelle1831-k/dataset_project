"""Undo journal: record mutations and replay inverses on ROLLBACK."""
from lexer import JOURNAL_CAP, ERR_BAD_ARG
from domain import Folder


def _copy(folder):
    """Detached value copy so later mutation cannot rewrite history."""
    return Folder(folder.fid, folder.parent, folder.size, folder.files)


class Journal:
    """Bounded stack of inverse-capable mutation records."""

    def __init__(self, capacity=JOURNAL_CAP):
        self._records = []
        self._capacity = capacity

    def record_add(self, folder):
        self._push({"kind": "add", "folder": _copy(folder)})

    def record_update(self, folder, old_size, old_files):
        self._push({"kind": "update", "folder": _copy(folder),
                    "old_size": old_size, "old_files": old_files})

    def record_remove(self, folder):
        self._push({"kind": "remove", "folder": _copy(folder)})

    def _push(self, record):
        self._records.append(record)
        if len(self._records) > self._capacity:
            del self._records[0]

    def length(self):
        return len(self._records)

    def rollback(self, steps, registry):
        """Revert the last steps records; returns (reverted, error)."""
        if steps < 1 or steps > len(self._records):
            return 0, ERR_BAD_ARG
        for record in reversed(self._records[-steps:]):
            kind = record["kind"]
            folder = record["folder"]
            if kind == "add":
                registry.remove(folder.fid)
            elif kind == "update":
                registry.update(folder.fid, record["old_size"], record["old_files"])
            elif kind == "remove":
                registry.add(folder)
        del self._records[-steps:]
        return steps, None
