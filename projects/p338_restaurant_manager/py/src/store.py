"""Core containers, lookups, capacity totals and state snapshots."""

MAX_DISHES = 64
MAX_STAFF = 16
MAX_HISTORY = 64
UNIT_COST = 180
BASE_CAPACITY = 500


def new_state(cash, stock):
    return {
        "cash": cash,
        "stock": stock,
        "tick": 0,
        "revenue": 0,
        "plates": 0,
        "cost": 0,
        "dishes": [],
        "staff": [],
    }


def find_dish(state, name):
    for dish in state["dishes"]:
        if dish["name"] == name:
            return dish
    return None


def find_staff(state, staff_id):
    for member in state["staff"]:
        if member["id"] == staff_id:
            return member
    return None


def total_capacity(state):
    cap = BASE_CAPACITY
    for member in state["staff"]:
        cap += member["skill"] * 10
    return cap


def total_wages(state):
    total = 0
    for member in state["staff"]:
        total += member["wage"]
    return total


def snapshot(state):
    return {
        "cash": state["cash"],
        "stock": state["stock"],
        "tick": state["tick"],
        "revenue": state["revenue"],
        "plates": state["plates"],
        "cost": state["cost"],
        "dishes": [dict(dish) for dish in state["dishes"]],
        "staff": [dict(member) for member in state["staff"]],
    }


def restore(state, snap):
    state.clear()
    state.update(snapshot(snap))
