"""State containers: car registry, race lanes and deep snapshot clones."""

MAX_CARS = 64
MAX_HISTORY = 64


def new_car(cid, accel, top_speed, nitro):
    return {
        "id": cid,
        "accel": accel,
        "top_speed": top_speed,
        "nitro": nitro,
        "best": 0,
        "wins": 0,
        "races": 0,
    }


def new_race(ia, ib, cid_a, cid_b):
    return {
        "ia": ia,
        "ib": ib,
        "a": cid_a,
        "b": cid_b,
        "pos_a": 0,
        "pos_b": 0,
        "spd_a": 0,
        "spd_b": 0,
        "boost_a": 0,
        "boost_b": 0,
        "ticks": 0,
        "active": True,
        "winner": "",
        "time": 0,
    }


def new_state():
    return {
        "track_len": 0,
        "cars": [],
        "race": None,
        "races_done": 0,
        "history": [],
    }


def find_car(state, cid):
    cars = state["cars"]
    for index in range(len(cars)):
        if cars[index]["id"] == cid:
            return index
    return -1


def get_car(state, cid):
    index = find_car(state, cid)
    if index < 0:
        return None
    return state["cars"][index]


def clone_car(car):
    return {
        "id": car["id"],
        "accel": car["accel"],
        "top_speed": car["top_speed"],
        "nitro": car["nitro"],
        "best": car["best"],
        "wins": car["wins"],
        "races": car["races"],
    }


def clone_state(state):
    cars = []
    for car in state["cars"]:
        cars.append(clone_car(car))
    race = None
    if state["race"] is not None:
        race = dict(state["race"])
    return {
        "track_len": state["track_len"],
        "cars": cars,
        "race": race,
        "races_done": state["races_done"],
    }


def restore_state(target, snap):
    cars = []
    for car in snap["cars"]:
        cars.append(clone_car(car))
    target["track_len"] = snap["track_len"]
    target["cars"] = cars
    target["race"] = dict(snap["race"]) if snap["race"] is not None else None
    target["races_done"] = snap["races_done"]
    return target
