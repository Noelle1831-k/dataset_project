"""Entity containers, deterministic level setup and snapshot support."""

KIND_WEIGHT = (0, 20, 100)
MAX_ENEMIES = 256
SHIP_FIELDS = ("level", "hp", "max_hp", "weapon", "shield", "engine",
               "credits", "kills", "shots")


class Game:
    def __init__(self):
        self.initialized = False
        self.level = 0
        self.hp = 0
        self.max_hp = 0
        self.weapon = 0
        self.shield = 0
        self.engine = 0
        self.credits = 0
        self.kills = 0
        self.shots = 0
        self.enemies = []


def base_hp(kind, level):
    if kind == 0:
        return 10 + level * 2
    if kind == 1:
        return 30 + level * 3
    return 200 + level * 20


def base_bounty(kind, level):
    if kind == 0:
        return 5 + level
    if kind == 1:
        return 12 + level * 2
    return 80 + level * 5


def setup_level(game, level):
    game.initialized = True
    game.level = level
    game.max_hp = 100 + 50 * level
    game.hp = game.max_hp
    game.weapon = 1
    game.shield = 0
    game.engine = 1
    game.credits = 100 + 25 * level
    game.kills = 0
    game.shots = 0
    game.enemies = []
    count = 4 + level // 3
    if count > 10:
        count = 10
    for i in range(count):
        kind = 0
        if level >= 3 and i == 0:
            kind = 2
        elif i % 3 == 1:
            kind = 1
        game.enemies.append({
            "id": "E" + str(i + 1),
            "kind": kind,
            "x": (level * 7 + i * 13) % 41 - 20,
            "y": (level * 5 + i * 11) % 31 - 15,
            "hp": base_hp(kind, level),
            "bounty": base_bounty(kind, level),
            "alive": True,
        })
    return count


def find_enemy(game, eid):
    for enemy in game.enemies:
        if enemy["id"] == eid:
            return enemy
    return None


def alive_enemies(game):
    result = []
    for enemy in game.enemies:
        if enemy["alive"]:
            result.append(enemy)
    return result


def alive_count(game):
    total = 0
    for enemy in game.enemies:
        if enemy["alive"]:
            total += 1
    return total


def destroyed_count(game):
    total = 0
    for enemy in game.enemies:
        if not enemy["alive"]:
            total += 1
    return total


def threat(enemy):
    return enemy["hp"] * 10 + enemy["bounty"] * 5 + KIND_WEIGHT[enemy["kind"]]


def snapshot(game):
    ship = {}
    for field in SHIP_FIELDS:
        ship[field] = getattr(game, field)
    enemies = []
    for enemy in game.enemies:
        enemies.append(dict(enemy))
    return (ship, enemies)


def restore(game, snap):
    ship, enemies = snap
    for field in SHIP_FIELDS:
        setattr(game, field, ship[field])
    game.enemies = []
    for enemy in enemies:
        game.enemies.append(dict(enemy))
