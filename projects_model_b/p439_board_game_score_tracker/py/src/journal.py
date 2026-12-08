"""Transaction history used for exact, newest-first rollback replay."""

from domain import Player


class Journal:
    """Append-only mutation log of compact before-images."""

    def __init__(self, limit=4096):
        self.entries = []
        self.limit = limit

    def _push(self, entry):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(entry)

    def record_register(self, pid):
        """A registration is undone by discarding the entity."""
        self._push(("register", pid, None))

    def record_update(self, pid, state):
        """Store the pre-update (score, plays) pair."""
        self._push(("update", pid, state))

    def record_remove(self, player, state):
        """Store the full entity image needed to recreate a removed row."""
        image = (player.pid, player.name, player.game, state[0], state[1])
        self._push(("remove", player.pid, image))

    def depth(self):
        """Number of mutations currently reversible."""
        return len(self.entries)

    def revert(self, count, registry):
        """Revert up to `count` newest mutations; return the applied total."""
        applied = 0
        while applied < count and self.entries:
            kind, pid, payload = self.entries.pop()
            if kind == "register":
                registry.remove(pid)
            elif kind == "update":
                player = registry.get(pid)
                if player is not None:
                    player.restore(payload)
            else:
                image = payload
                entity = registry.restore(image[0], image[1], image[2], image[3], image[4])
                entity.valid()
            applied += 1
        registry.counters["rollbacks"] += applied
        return applied


def rebuild_payload(image):
    """Reconstruct a Player from a stored journal image tuple."""
    return Player(image[0], image[1], image[2]).restore((image[3], image[4]))
