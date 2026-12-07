"""Core store containers: state initialization, SKU lookup and snapshots."""


class GameState:
    def __init__(self):
        self.ready = False
        self.day = 0
        self.cash = 0
        self.capacity = 0
        self.reputation = 0
        self.units_sold = 0
        self.revenue = 0
        self.cogs = 0
        self.wages = 0
        self.lost = 0
        self.stockouts = 0
        self.skus = {}
        self.staff = {}

    def reset(self, cash, capacity):
        self.ready = True
        self.day = 0
        self.cash = cash
        self.capacity = capacity
        self.reputation = 50
        self.units_sold = 0
        self.revenue = 0
        self.cogs = 0
        self.wages = 0
        self.lost = 0
        self.stockouts = 0
        self.skus = {}
        self.staff = {}


def new_state(cash, capacity):
    state = GameState()
    state.reset(cash, capacity)
    return state


def find_sku(state, sku_id):
    if sku_id in state.skus:
        return state.skus[sku_id]
    return None


def make_sku(sku_id):
    return {
        "id": sku_id,
        "qty": 0,
        "cost": 0,
        "price": 0,
        "sold": 0,
        "revenue": 0,
        "cogs": 0,
        "stockouts": 0,
    }


def used_capacity(state):
    total = 0
    for sku in state.skus.values():
        total += sku["qty"]
    return total


def staff_count(state):
    return len(state.staff)


def total_wages(state):
    total = 0
    for wage in state.staff.values():
        total += wage
    return total


def snapshot(state):
    skus = {}
    for sku_id, sku in state.skus.items():
        skus[sku_id] = dict(sku)
    return {
        "ready": state.ready,
        "day": state.day,
        "cash": state.cash,
        "capacity": state.capacity,
        "reputation": state.reputation,
        "units_sold": state.units_sold,
        "revenue": state.revenue,
        "cogs": state.cogs,
        "wages": state.wages,
        "lost": state.lost,
        "stockouts": state.stockouts,
        "skus": skus,
        "staff": dict(state.staff),
    }


def restore(state, snap):
    state.ready = snap["ready"]
    state.day = snap["day"]
    state.cash = snap["cash"]
    state.capacity = snap["capacity"]
    state.reputation = snap["reputation"]
    state.units_sold = snap["units_sold"]
    state.revenue = snap["revenue"]
    state.cogs = snap["cogs"]
    state.wages = snap["wages"]
    state.lost = snap["lost"]
    state.stockouts = snap["stockouts"]
    state.skus = {}
    for sku_id, sku in snap["skus"].items():
        state.skus[sku_id] = dict(sku)
    state.staff = dict(snap["staff"])
