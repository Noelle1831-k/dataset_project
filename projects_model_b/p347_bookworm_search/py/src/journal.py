"""Transaction log with inverse snapshots for rollback replay."""
from lexer import LexError


class JournalLog:
    """Append-only history of mutating operations."""

    def __init__(self):
        self._entries = []
        self._seq = 0

    def __len__(self):
        return len(self._entries)

    def record(self, op, bid, before):
        """Append one mutation; `before` is None for a fresh insert."""
        self._seq += 1
        entry = {"seq": self._seq, "op": op, "bid": bid, "before": before}
        self._entries.append(entry)
        return entry["seq"]

    def pending(self):
        """Number of replayable entries."""
        return len(self._entries)

    def replay(self, repo, steps):
        """Undo up to `steps` newest entries and return the undo lines."""
        if not self._entries:
            raise LexError("EMPTY", "journal")
        lines = []
        applied = 0
        while applied < steps and self._entries:
            entry = self._entries.pop()
            op = entry["op"]
            bid = entry["bid"]
            before = entry["before"]
            if op == "REGISTER":
                if repo.get(bid) is not None:
                    repo.remove(bid)
            elif op == "REMOVE":
                if before is not None and repo.get(bid) is None:
                    repo.add(before)
            elif op == "UPDATE":
                if before is not None and repo.get(bid) is not None:
                    repo.replace(before)
            lines.append("UNDO {}|{}|{}".format(entry["seq"], op, bid))
            applied += 1
        return applied, lines

    def history(self, limit=32):
        """Return the newest `limit` entries as canonical text."""
        out = []
        for entry in self._entries[-limit:]:
            out.append("{}|{}|{}".format(entry["seq"], entry["op"], entry["bid"]))
        return out

    def clear(self):
        """Drop the log; sequence numbers restart at one."""
        self._entries = []
        self._seq = 0
