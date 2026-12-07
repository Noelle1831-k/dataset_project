"""World container, roster storage, lookup and base aggregate helpers."""

MAX_CAPACITY = 128
MAX_UNDO = 128
MAX_ID = 1000000
STATUS_ACTIVE = 0
STATUS_HUNTED = 1
STATUS_ESCAPED = 2


class World:
    """Mutable simulation state with a bounded roster and undo log."""

    def __init__(self):
        self.inited = False
        self.capacity = 0
        self.roster = []
        self.total_reward = 0
        self.total_damage = 0
        self.tracks = 0
        self.hunted = 0
        self.escaped = 0
        self.undos = 0
        self.history = []


def new_world():
    return World()


def reset_world(world, capacity):
    """Clear every counter and the snapshot log for a fresh hunt."""
    world.inited = True
    world.capacity = capacity
    world.roster = []
    world.total_reward = 0
    world.total_damage = 0
    world.tracks = 0
    world.hunted = 0
    world.escaped = 0
    world.undos = 0
    world.history = []
    return world


def find_monster(world, monster_id):
    """Linear roster lookup by identifier."""
    for mon in world.roster:
        if mon["id"] == monster_id:
            return mon
    return None


def remove_monster(world, monster_id):
    """Drop a monster from the roster, returning True on success."""
    for i in range(len(world.roster)):
        if world.roster[i]["id"] == monster_id:
            world.roster.pop(i)
            return True
    return False


def clone_roster(world):
    return [dict(mon) for mon in world.roster]


def active_count(world):
    count = 0
    for mon in world.roster:
        if mon["status"] == STATUS_ACTIVE:
            count += 1
    return count


def active_hp_total(world):
    total = 0
    for mon in world.roster:
        if mon["status"] == STATUS_ACTIVE:
            total += mon["hp"]
    return total


def max_active_threat(world):
    best = 0
    for mon in world.roster:
        if mon["status"] == STATUS_ACTIVE and mon["threat"] > best:
            best = mon["threat"]
    return best
