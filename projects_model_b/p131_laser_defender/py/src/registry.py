"""Indexed repository for active hostile craft."""

from domain import MAX_ENEMIES


class Registry:
    """Small indexed collection with deterministic lookup and aggregation."""

    def __init__(self, state):
        self.state = state

    def get(self, ident):
        for enemy in self.state.enemies:
            if enemy.ident == ident:
                return enemy
        return None

    def add(self, enemy):
        if self.get(enemy.ident) is not None:
            return "ERR EXISTS id=" + enemy.ident
        if len(self.state.enemies) >= MAX_ENEMIES:
            return "ERR LIMIT arena full"
        self.state.enemies.append(enemy)
        self.state.total_spawned += 1
        return None

    def remove(self, ident):
        enemy = self.get(ident)
        if enemy is None:
            return None
        self.state.enemies.remove(enemy)
        self.state.total_removed += 1
        return enemy

    def ordered(self):
        """Return references in nearest-first, ASCII-id tie order."""
        return sorted(self.state.enemies, key=lambda item: (item.distance, item.ident))

    def totals(self):
        return (len(self.state.enemies), sum(item.hp for item in self.state.enemies),
                sum(item.speed for item in self.state.enemies))

    def lane_rows(self):
        rows = []
        for lane in range(8):
            members = [item for item in self.state.enemies if item.lane == lane]
            near = min((item.distance for item in members), default=-1)
            rows.append((lane, len(members), near, sum(item.speed for item in members)))
        return rows
