"""Undo stack holding full state snapshots for inverse replay."""

UNDO_LIMIT = 50


def copy_store(store):
    """Deep copy of players and their nested record maps."""
    players = {}
    for pid, player in store["players"].items():
        recs = {}
        for mid, rec in player["recs"].items():
            recs[mid] = {
                "match": rec["match"],
                "points": rec["points"],
                "minutes": rec["minutes"],
                "assists": rec["assists"],
            }
        players[pid] = {
            "id": player["id"],
            "name": player["name"],
            "team": player["team"],
            "role": player["role"],
            "recs": recs,
        }
    return {"players": players}


class History:
    """Bounded stack of (action label, snapshot) pairs."""

    def __init__(self, limit=UNDO_LIMIT):
        self.limit = limit
        self.stack = []

    def snapshot(self, store, action):
        self.stack.append((action, copy_store(store)))
        while len(self.stack) > self.limit:
            self.stack.pop(0)

    def undo(self, store):
        if len(self.stack) == 0:
            return None
        action, snap = self.stack.pop()
        store["players"] = snap["players"]
        return action

    def depth(self):
        return len(self.stack)
