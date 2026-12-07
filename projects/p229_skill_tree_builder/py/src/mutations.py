"""State-changing commands for the skill tree."""

import history
import store


def add_node(state, node_id, name, cost, power, prereq):
    if store.find_node(state, node_id) is not None:
        return "DUP"
    if prereq != 0 and store.find_node(state, prereq) is None:
        return "PREREQ"
    node = {
        "id": node_id,
        "name": name,
        "cost": cost,
        "power": power,
        "prereq": prereq,
        "learned": False,
        "order": state["next_order"],
    }
    state["next_order"] += 1
    state["nodes"][node_id] = node
    history.push(state, {"kind": "ADD", "id": node_id})
    return None


def update_node(state, node_id, cost, power):
    node = store.find_node(state, node_id)
    if node is None:
        return "ID"
    if node["learned"]:
        return "STATE"
    history.push(state, {"kind": "UPDATE", "id": node_id,
                          "cost": node["cost"], "power": node["power"]})
    node["cost"] = cost
    node["power"] = power
    return None


def remove_node(state, node_id):
    node = store.find_node(state, node_id)
    if node is None:
        return "ID"
    if node["learned"]:
        return "STATE"
    dependent = False
    for other in state["nodes"].values():
        if other["prereq"] == node_id:
            dependent = True
            break
    if dependent:
        return "DEPEND"
    history.push(state, {"kind": "REMOVE", "id": node_id,
                          "node": store.node_record(node)})
    del state["nodes"][node_id]
    return None


def learn_node(state, node_id):
    node = store.find_node(state, node_id)
    if node is None:
        return "ID"
    if node["learned"]:
        return "STATE"
    if node["prereq"] != 0:
        parent = store.find_node(state, node["prereq"])
        if parent is None or not parent["learned"]:
            return "PREREQ"
    if node["cost"] > store.remaining_points(state):
        return "POINTS"
    history.push(state, {"kind": "LEARN", "id": node_id})
    node["learned"] = True
    return None


def ready_nodes(state):
    result = []
    for node in state["nodes"].values():
        if node["learned"]:
            continue
        if node["prereq"] == 0:
            result.append(node)
            continue
        parent = store.find_node(state, node["prereq"])
        if parent is not None and parent["learned"]:
            result.append(node)
    return result
