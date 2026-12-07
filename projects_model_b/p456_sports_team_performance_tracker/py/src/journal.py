"""LIFO transaction journal storing compact inverse actions."""

from domain import undo_match


class JournalLog:
    """Records only reversible state deltas, keeping replay exact."""

    def __init__(self):
        self.entries = []

    def record_create(self, name):
        self.entries.append({"kind": "create", "name": name})

    def record_update(self, name, old_league):
        self.entries.append({"kind": "update", "name": name, "old": old_league})

    def record_match(self, name, goals, assists, shots, possession, result, old_last):
        self.entries.append({
            "kind": "match", "name": name, "goals": goals, "assists": assists,
            "shots": shots, "possession": possession, "result": result,
            "old_last": old_last,
        })

    def size(self):
        return len(self.entries)

    def rollback(self, registry, steps):
        undone = 0
        while undone < steps and self.entries:
            entry = self.entries.pop()
            team = registry.get(entry["name"])
            if entry["kind"] == "create":
                registry.remove(entry["name"])
            elif entry["kind"] == "update" and team is not None:
                team.league = entry["old"]
            elif entry["kind"] == "match" and team is not None:
                undo_match(team, entry["goals"], entry["assists"],
                           entry["shots"], entry["possession"],
                           entry["result"], entry["old_last"])
            undone += 1
        return undone
