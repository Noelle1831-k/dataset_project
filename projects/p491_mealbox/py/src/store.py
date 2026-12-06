"""In-memory entity containers, indexing and capacity rules for MealBox."""

MAX_DISHES = 1024
MAX_BOXES = 1024
MAX_PICKS = 4
MAX_HISTORY = 2048

STATUS_OPEN = 0
STATUS_CONFIRMED = 1
STATUS_CANCELLED = 2
STATUS_NAMES = ("OPEN", "CONFIRMED", "CANCELLED")


def init_state():
    """Build the single mutable world the CLI loop threads through."""
    state = {"dishes": [], "boxes": [], "history": []}
    return state


def make_dish(dish_id, restaurant, prep, price, cals):
    return {
        "id": dish_id,
        "restaurant": restaurant,
        "prep": prep,
        "price": price,
        "cals": cals,
    }


def make_box(box_id, user, day):
    return {
        "id": box_id,
        "user": user,
        "day": day,
        "status": STATUS_OPEN,
        "picks": [],
        "total": 0,
        "subtotal": 0,
        "prep": 0,
        "slot": 0,
    }


def find_dish(state, dish_id):
    for dish in state["dishes"]:
        if dish["id"] == dish_id:
            return dish
    return None


def find_box(state, box_id):
    for box in state["boxes"]:
        if box["id"] == box_id:
            return box
    return None


def pick_index(box, dish_id):
    """Index of dish_id inside the box pick list, or -1 when absent."""
    index = 0
    while index < len(box["picks"]):
        if box["picks"][index] == dish_id:
            return index
        index += 1
    return -1


def remove_dish(state, dish_id):
    index = 0
    while index < len(state["dishes"]):
        if state["dishes"][index]["id"] == dish_id:
            del state["dishes"][index]
            return True
        index += 1
    return False


def remove_box(state, box_id):
    index = 0
    while index < len(state["boxes"]):
        if state["boxes"][index]["id"] == box_id:
            del state["boxes"][index]
            return True
        index += 1
    return False


def dish_capacity(state):
    """Catalog bound guard checked by the DISH command."""
    return len(state["dishes"]) < MAX_DISHES


def box_capacity(state):
    """Box bound guard checked by the BOX command."""
    return len(state["boxes"]) < MAX_BOXES
