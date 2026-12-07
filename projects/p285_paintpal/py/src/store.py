"""Workspace state, stroke lookup, and clipped geometry."""


def new_store():
    return {
        "width": 0,
        "height": 0,
        "ready": False,
        "items": {},
        "history": [],
    }


def reset_canvas(store, width, height):
    store["width"] = width
    store["height"] = height
    store["ready"] = True
    store["items"].clear()
    store["history"].clear()


def copy_item(item):
    return dict(item)


def find_item(store, ident):
    return store["items"].get(ident)


def insert_item(store, item):
    if item["id"] in store["items"]:
        return False
    store["items"][item["id"]] = copy_item(item)
    return True


def replace_item(store, item):
    store["items"][item["id"]] = copy_item(item)


def remove_item(store, ident):
    if ident not in store["items"]:
        return None
    item = store["items"].pop(ident)
    return item


def sorted_ids(store):
    return sorted(store["items"].keys())


def clipped_area(store, item):
    left = max(0, item["x"])
    top = max(0, item["y"])
    right = min(store["width"], item["x"] + item["w"])
    bottom = min(store["height"], item["y"] + item["h"])
    width = right - left
    height = bottom - top
    if width <= 0 or height <= 0:
        return 0
    return width * height


def stroke_weight(store, item):
    return clipped_area(store, item) * item["opacity"]


def all_items(store):
    return [store["items"][ident] for ident in sorted_ids(store)]
