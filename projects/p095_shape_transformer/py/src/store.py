"""Entity storage, lookup, and exact area arithmetic."""

MAX_SHAPES = 1000
MAX_HISTORY = 2000
KINDS = ("rect", "circle", "tri")


def new_state(width, height):
    """Create a fresh canvas state with empty shape and history slots."""
    return {
        "cw": width,
        "ch": height,
        "shapes": [],
        "history": [],
    }


def copy_shape(shape):
    """Copy a shape dict so history snapshots cannot alias live state."""
    return dict(shape)


def find_index(state, shape_id):
    """Return the live index for an id, or -1 when it is absent."""
    shapes = state["shapes"]
    for i in range(len(shapes)):
        if shapes[i]["id"] == shape_id:
            return i
    return -1


def shape_area(shape):
    """Compute area with integer-only, cross-language stable formulas."""
    base = shape["w"] * shape["h"]
    if shape["kind"] == "rect":
        return base
    if shape["kind"] == "tri":
        return (base + 1) // 2
    return (3 * base) // 4


def refresh_area(shape):
    """Store the derived area after any width or height mutation."""
    shape["area"] = shape_area(shape)
    return shape["area"]


def add_shape(state, shape):
    """Append a new shape unless the live capacity has been reached."""
    if len(state["shapes"]) >= MAX_SHAPES:
        return False
    refresh_area(shape)
    state["shapes"].append(shape)
    return True


def remove_at(state, index):
    """Remove a shape by index and return the removed object."""
    if index < 0 or index >= len(state["shapes"]):
        return None
    return state["shapes"].pop(index)


def count_kind(state, kind):
    """Count live shapes of one kind for reports and tests."""
    total = 0
    for shape in state["shapes"]:
        if shape["kind"] == kind:
            total += 1
    return total


def kind_index(kind):
    """Map a kind name to a stable small index."""
    for i in range(len(KINDS)):
        if KINDS[i] == kind:
            return i
    return -1
