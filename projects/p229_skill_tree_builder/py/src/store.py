"""In-memory skill tree state and node lookup helpers."""

MAX_NODES = 1200


def new_store():
    return {
        "initialized": False,
        "label": "",
        "total": 0,
        "nodes": {},
        "next_order": 0,
    }


def reset_store(store, label, points):
    store["initialized"] = True
    store["label"] = label
    store["total"] = points
    store["nodes"] = {}
    store["next_order"] = 0


def find_node(store, node_id):
    return store["nodes"].get(node_id)


def node_count(store):
    return len(store["nodes"])


def learned_count(store):
    count = 0
    for node in store["nodes"].values():
        if node["learned"]:
            count += 1
    return count


def used_points(store):
    total = 0
    for node in store["nodes"].values():
        if node["learned"]:
            total += node["cost"]
    return total


def remaining_points(store):
    return store["total"] - used_points(store)


def node_record(node):
    return {
        "id": node["id"],
        "name": node["name"],
        "cost": node["cost"],
        "power": node["power"],
        "prereq": node["prereq"],
        "learned": node["learned"],
        "order": node["order"],
    }
