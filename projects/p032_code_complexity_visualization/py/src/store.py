"""Entity storage, hierarchy lookup, and snapshot helpers."""


def new_state():
    return {"items": {}, "children": {}, "undo": []}


def create_item(state, ident, parent, name, loc, cc, dup):
    item = {"id": ident, "parent": parent, "name": name, "loc": loc,
            "cc": cc, "dup": dup}
    state["items"][ident] = item
    state["children"].setdefault(parent, []).append(ident)
    state["children"].setdefault(ident, [])
    return item


def get_item(state, ident):
    return state["items"].get(ident)


def delete_item(state, ident):
    item = state["items"][ident]
    state["children"][item["parent"]].remove(ident)
    state["children"].pop(ident, None)
    del state["items"][ident]
    return item


def children_of(state, ident):
    return list(state["children"].get(ident, []))


def has_children(state, ident):
    return len(state["children"].get(ident, [])) > 0


def depth_of(state, ident):
    depth = 1
    cursor = get_item(state, ident)
    seen = 0
    while cursor is not None and cursor["parent"] != 0 and seen <= len(state["items"]):
        cursor = get_item(state, cursor["parent"])
        depth += 1
        seen += 1
    return depth


def snapshot(state):
    return {
        "items": {key: dict(value) for key, value in state["items"].items()},
        "children": {key: list(value) for key, value in state["children"].items()},
    }


def restore(state, snap):
    state["items"] = {key: dict(value) for key, value in snap["items"].items()}
    state["children"] = {key: list(value) for key, value in snap["children"].items()}
