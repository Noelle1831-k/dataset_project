"""In-memory road network and deterministic ordering helpers."""


def init_state():
    return {"roads": {}, "history": []}


def make_road(road_id, left, right, length, quality):
    return {
        "id": road_id,
        "a": left,
        "b": right,
        "length": length,
        "quality": quality,
        "flow": 0,
        "accident": 0,
    }


def clone_road(road):
    if road is None:
        return None
    return dict(road)


def get_road(state, road_id):
    return state["roads"].get(road_id)


def store_road(state, road):
    state["roads"][road["id"]] = road


def remove_road(state, road_id):
    state["roads"].pop(road_id, None)


def sorted_roads(state):
    return [state["roads"][key] for key in sorted(state["roads"].keys())]


def incident_roads(state, node):
    rows = []
    for road in state["roads"].values():
        if road["a"] == node or road["b"] == node:
            rows.append(road)
    return sorted(rows, key=lambda item: item["id"])


def node_exists(state, node):
    for road in state["roads"].values():
        if road["a"] == node or road["b"] == node:
            return True
    return False


def road_count(state):
    return len(state["roads"])
