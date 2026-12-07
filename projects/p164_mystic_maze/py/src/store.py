"""Core maze/hero containers, indexing and deterministic state initialization."""

from parser import MAX_CHAMBERS, MAX_HEROES


class State:
    def __init__(self):
        self.inited = False
        self.n = 0
        self.danger = []
        self.loot = []
        self.chamber_item = []
        self.cleared = []
        self.heroes = []
        self.loot_total = 0
        self.moves = 0


def new_state():
    return State()


def init_maze(state, n):
    if n < 1 or n > MAX_CHAMBERS:
        return False
    state.n = n
    state.danger = []
    state.loot = []
    state.chamber_item = []
    state.cleared = []
    for i in range(1, n + 1):
        state.danger.append(((i * i) % 9) + 1)
        state.loot.append(((i * 3) % 7) + 1)
        state.chamber_item.append(i % 3)
        state.cleared.append(0)
    state.heroes = []
    state.loot_total = 0
    state.moves = 0
    state.inited = True
    add_hero(state, 1, 5, 3, 40)
    return True


def add_hero(state, hero_id, atk, defense, hp):
    if hero_id < 1 or hero_id > MAX_HEROES:
        return None
    if find_hero(state, hero_id) is not None:
        return None
    hero = {
        "id": hero_id,
        "atk": atk,
        "def": defense,
        "hp": hp,
        "maxhp": hp,
        "pos": 1,
        "score": 0,
        "alive": 1,
        "bag": [0, 0, 0],
    }
    state.heroes.append(hero)
    return hero


def find_hero(state, hero_id):
    for hero in state.heroes:
        if hero["id"] == hero_id:
            return hero
    return None


def clamp_position(state, pos):
    if pos < 1:
        return 1
    if pos > state.n:
        return state.n
    return pos


def count_cleared(state):
    total = 0
    for flag in state.cleared:
        if flag:
            total += 1
    return total


def living_hp(state):
    total = 0
    for hero in state.heroes:
        if hero["alive"]:
            total += hero["hp"]
    return total
