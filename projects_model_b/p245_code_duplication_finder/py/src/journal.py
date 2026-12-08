"""Inverse-operation journal supporting deterministic rollback replay."""

from domain import MAX_HISTORY, SourceFile


class JournalLog:
    """Bounded stack of inverse records for registry mutations."""

    def __init__(self):
        self.entries = []

    def record(self, kind, name, previous_ids):
        """Remember how to undo one REGISTER/UPDATE/REMOVE mutation."""
        self.entries.append({"kind": kind, "name": name, "prev": list(previous_ids)})
        if len(self.entries) > MAX_HISTORY:
            self.entries.pop(0)

    def depth(self):
        return len(self.entries)

    def rollback(self, count, repo):
        """Undo the newest `count` mutations and return the surviving depth."""
        for _ in range(count):
            entry = self.entries.pop()
            if entry["kind"] == "REGISTER":
                repo.drop(entry["name"])
            elif entry["kind"] == "UPDATE":
                repo.set_tokens(entry["name"], entry["prev"])
            else:
                repo.restore(SourceFile(entry["name"], entry["prev"]))
        return len(self.entries)

    def kinds(self):
        return [entry["kind"] for entry in self.entries]
