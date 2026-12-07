"""Core sanctuary container, lookup helpers and state snapshots."""

MAX_ANIMALS = 50
MAX_HISTORY = 16


def new_state():
    return {
        "initialized": False,
        "capacity": 0,
        "food": 0,
        "animals": [],
        "released": 0,
        "steps": 0,
        "history": [],
    }


def init_state(capacity, food):
    state = new_state()
    state["initialized"] = True
    state["capacity"] = capacity
    state["food"] = food
    return state


def find_index(state, animal_id):
    animals = state["animals"]
    for index in range(len(animals)):
        if animals[index]["id"] == animal_id:
            return index
    return -1


def find_animal(state, animal_id):
    index = find_index(state, animal_id)
    if index < 0:
        return None
    return state["animals"][index]


def add_animal(state, animal):
    if len(state["animals"]) >= state["capacity"]:
        return False
    state["animals"].append(animal)
    return True


def remove_animal(state, index):
    if index < 0 or index >= len(state["animals"]):
        return None
    animal = state["animals"].pop(index)
    return animal


def snapshot(state):
    copies = []
    for animal in state["animals"]:
        copies.append(dict(animal))
    return {
        "animals": copies,
        "food": state["food"],
        "released": state["released"],
        "steps": state["steps"],
    }


def restore(state, record):
    state["animals"] = [dict(animal) for animal in record["animals"]]
    state["food"] = record["food"]
    state["released"] = record["released"]
    state["steps"] = record["steps"]


def count_animals(state):
    return len(state["animals"])
