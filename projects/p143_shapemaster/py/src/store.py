"""In-memory shape container, index and geometric area model."""

from parser import valid_type

TYPE_ORDER = ("rect", "circle", "tri", "poly")


def shape_area(shape):
    """Exact integer area for every supported shape kind."""
    w = shape["w"]
    h = shape["h"]
    kind = shape["type"]
    if kind == "rect":
        return w * h
    if kind == "tri":
        return (w * h) // 2
    if kind == "poly":
        return (w * h * 3) // 4
    radius = (w + 1) // 2
    return 3 * radius * radius


def new_shape(sid, kind, x, y, w, h, color, seq):
    return {
        "id": sid,
        "type": kind,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "color": color,
        "group": 0,
        "seq": seq,
        "area": 0,
    }


def init_state():
    return {"shapes": {}, "sequence": 0, "history": []}


def add_shape(state, shape):
    state["shapes"][shape["id"]] = shape
    state["sequence"] += 1
    state["sequence"] = state["sequence"] if state["sequence"] > 0 else 1
    return True


def find_shape(state, sid):
    return state["shapes"].get(sid)


def all_shapes(state):
    """Return every shape in insertion order (seq ascending, id tie-break)."""
    items = list(state["shapes"].values())
    items.sort(key=lambda s: (s["seq"], s["id"]))
    return items


def snapshot(state):
    """Deep copy of the shape table, used by the undo stack."""
    frame = {}
    for sid, shape in state["shapes"].items():
        frame[sid] = dict(shape)
    return frame


def restore(state, frame):
    state["shapes"] = {}
    for sid, shape in frame.items():
        state["shapes"][sid] = dict(shape)
    return len(state["shapes"])


def type_index(kind):
    idx = 0
    while idx < len(TYPE_ORDER):
        if TYPE_ORDER[idx] == kind:
            return idx
        idx += 1
    return -1


def is_known_type(kind):
    return valid_type(kind) and type_index(kind) >= 0
