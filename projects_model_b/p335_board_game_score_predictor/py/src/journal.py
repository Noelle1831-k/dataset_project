"""Append-only transaction journal with exact inverse replay."""


class Journal:
    """Maintains one aggregate snapshot per state-changing action."""

    def __init__(self):
        self.entries = []

    def record_register(self, player_id):
        """Snapshot a registration for inverse removal."""
        self.entries.append({
            "kind": "REGISTER",
            "player_id": player_id,
        })

    def record_score(self, player_id, game_code, score, prev_matches,
                     prev_total, prev_best, prev_last):
        """Snapshot the profile aggregate before a score is folded in."""
        self.entries.append({
            "kind": "RECORD",
            "player_id": player_id,
            "game_code": game_code,
            "score": score,
            "matches": prev_matches,
            "total": prev_total,
            "best": prev_best,
            "last": prev_last,
        })

    def remaining(self):
        """Number of currently reversible actions."""
        return len(self.entries)

    def rollback(self, registry, steps):
        """Undo the newest steps in LIFO order without new journal writes."""
        if steps < 1 or steps > len(self.entries):
            return None
        for _ in range(steps):
            entry = self.entries.pop()
            player = registry.find(entry["player_id"])
            if entry["kind"] == "RECORD":
                if player is None:
                    return None
                player.matches = entry["matches"]
                player.total = entry["total"]
                player.best = entry["best"]
                player.last = entry["last"]
                registry.pop_score(entry["game_code"])
            else:
                if not registry.remove(entry["player_id"]):
                    return None
        return self.remaining()


def replay_depth(journal, requested):
    """Report whether a requested rollback depth is possible."""
    return 1 <= requested <= journal.remaining()
