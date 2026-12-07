"""Transactional history with reverse replay for rollback."""

from lexer import ProtocolError


class Journal:
    """A LIFO stack of mutation records describing how to undo them."""

    def __init__(self):
        self.entries = []
        self.applied = 0

    def depth(self):
        return len(self.entries)

    def record(self, entry):
        self.entries.append(entry)
        self.applied += 1

    def undo(self, reg, steps):
        """Reverse the last `steps` mutations, newest first."""
        if steps < 1 or steps > len(self.entries):
            raise ProtocolError("RANGE")
        done = 0
        while done < steps:
            entry = self.entries.pop()
            kind = entry["kind"]
            if kind == "add_nb":
                reg.drop_notebook(entry["nb"])
            elif kind == "add_note":
                reg.delete_note(entry["note"])
            elif kind == "upd_note":
                reg.restore_note(entry["before"])
            elif kind == "rm_note":
                reg.restore_note(entry["note"])
            done += 1
        return done

    def describe(self, limit=3):
        """Render the newest records for diagnostic reporting."""
        lines = []
        tail = self.entries[-limit:] if limit > 0 else []
        for entry in reversed(tail):
            lines.append("J %s %d" % (entry["kind"], entry.get("seq", 0)))
        return lines
