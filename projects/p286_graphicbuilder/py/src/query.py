"""Layer filtering and canonical scene listings."""

from parser import parse_int, require_count, within
from store import shape_area


def collect_layer(shapes, layer):
    """Return matching live shapes in ascending id order."""
    selected = []
    for shape in shapes:
        if layer == -1 or shape["layer"] == layer:
            selected.append(shape)
    selected.sort(key=lambda item: item["id"])
    return selected


def format_shape(shape):
    """Stable wire representation including derived area."""
    return "SHAPE {} {} {} {} {} {} {} {} {}".format(
        shape["id"], shape["layer"], shape["x"], shape["y"],
        shape["w"], shape["h"], shape["color"], shape["opacity"],
        shape_area(shape)
    )


def list_command(state, args):
    """LIST layer emits a count header followed by matching shape rows."""
    if not require_count(args, 1):
        return ["ERR SYNTAX"]
    try:
        layer = parse_int(args[0])
    except ValueError:
        return ["ERR SYNTAX"]
    if layer != -1 and not within(layer, 0, 9):
        return ["ERR DOMAIN"]
    selected = collect_layer(state["shapes"], layer)
    lines = ["COUNT " + str(len(selected))]
    for shape in selected:
        lines.append(format_shape(shape))
    return lines
