"""Entity containers and warehouse state initialization."""

HOLD_RATE = 1


class Sku:
    __slots__ = ("name", "on_hand", "avg_cost", "sold", "revenue", "stockouts", "demand")

    def __init__(self, name):
        self.name = name
        self.on_hand = 0
        self.avg_cost = 0
        self.sold = 0
        self.revenue = 0
        self.stockouts = 0
        self.demand = 0


class State:
    __slots__ = ("ready", "cash", "capacity", "tick", "holding", "cogs", "skus", "history")

    def __init__(self):
        self.ready = False
        self.cash = 0
        self.capacity = 0
        self.tick = 0
        self.holding = 0
        self.cogs = 0
        self.skus = {}
        self.history = []


def new_state(cash, capacity):
    state = State()
    state.ready = True
    state.cash = cash
    state.capacity = capacity
    return state


def find_sku(state, name):
    return state.skus.get(name)


def ensure_sku(state, name):
    sku = state.skus.get(name)
    if sku is None:
        sku = Sku(name)
        state.skus[name] = sku
    return sku


def total_onhand(state):
    units = 0
    for sku in state.skus.values():
        units += sku.on_hand
    return units


def sku_count(state):
    return len(state.skus)


def accrue_holding(state):
    state.holding += total_onhand(state) * HOLD_RATE
