"""Entity containers and world state for the Survival Showdown engine."""

MAX_ENEMIES = 200
AMMO_CAP = 30
START_AMMO = 10
KIND_BITE = {"GRUNT": 3, "SWARM": 1, "BRUTE": 8, "ELITE": 5}


class Enemy:
    """A single hostile unit inside the shrinking arena."""

    def __init__(self, eid, kind, hp, bounty, dist, speed):
        self.eid = eid
        self.kind = kind
        self.hp = hp
        self.bounty = bounty
        self.dist = dist
        self.speed = speed

    def bite(self):
        return KIND_BITE[self.kind]


class GameState:
    """All mutable world data; rebuilt only by INIT."""

    def __init__(self):
        self.initialized = False
        self.reset(1, 1, 1, 1)

    def reset(self, radius, interval, amount, player_hp):
        self.initialized = True
        self.tick = 0
        self.arena = radius
        self.init_radius = radius
        self.shrink_interval = interval
        self.shrink_amount = amount
        self.max_hp = player_hp
        self.hp = player_hp
        self.ammo = START_AMMO
        self.score = 0
        self.kills = 0
        self.combo = 0
        self.best_combo = 0
        self.shots = 0
        self.hits = 0
        self.alive = True
        self.enemies = []

    def find(self, eid):
        for enemy in self.enemies:
            if enemy.eid == eid:
                return enemy
        return None

    def add(self, enemy):
        self.enemies.append(enemy)
        return enemy

    def drop(self, eid):
        kept = [enemy for enemy in self.enemies if enemy.eid != eid]
        removed = len(kept) != len(self.enemies)
        self.enemies = kept
        return removed

    def count(self):
        return len(self.enemies)


def clone_state(state):
    """Deep-copy the world so history snapshots stay independent."""
    copy = GameState()
    copy.initialized = state.initialized
    copy.tick = state.tick
    copy.arena = state.arena
    copy.init_radius = state.init_radius
    copy.shrink_interval = state.shrink_interval
    copy.shrink_amount = state.shrink_amount
    copy.max_hp = state.max_hp
    copy.hp = state.hp
    copy.ammo = state.ammo
    copy.score = state.score
    copy.kills = state.kills
    copy.combo = state.combo
    copy.best_combo = state.best_combo
    copy.shots = state.shots
    copy.hits = state.hits
    copy.alive = state.alive
    copy.enemies = []
    for enemy in state.enemies:
        copy.enemies.append(Enemy(enemy.eid, enemy.kind, enemy.hp, enemy.bounty, enemy.dist, enemy.speed))
    return copy
