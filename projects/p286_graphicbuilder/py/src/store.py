"""Scene storage primitives and stable shape indexing."""


def make_shape(shape_id, layer, x, y, w, h, color, opacity):
    """Build the canonical shape record used by every module."""
    return {
        "id": shape_id,
        "layer": layer,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "color": color,
        "opacity": opacity,
    }


def clone_shape(shape):
    """Copy a shape so history entries never alias live state."""
    return dict(shape)


def shape_area(shape):
    """Rectangle area in device units."""
    return shape["w"] * shape["h"]


def find_index(shapes, shape_id):
    """Locate an id in the flat scene array."""
    for index, shape in enumerate(shapes):
        if shape["id"] == shape_id:
            return index
    return -1


def get_shape(shapes, shape_id):
    """Return a live shape or None for an absent id."""
    index = find_index(shapes, shape_id)
    if index < 0:
        return None
    return shapes[index]


def insert_at(shapes, index, shape):
    """Insert while preserving history-restored ordering."""
    shapes.insert(index, shape)


def remove_at(shapes, index):
    """Remove by validated array position."""
    return shapes.pop(index)


def init_state():
    """Create an empty scene with a bounded undo log."""
    return {"shapes": [], "history": []}
