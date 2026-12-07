"""Integer-only scene aggregates and union bounds."""


def compute_stats(shapes):
    """Return totals and a union box; empty scenes use zero sentinels."""
    if not shapes:
        return (0, 0, 0, 0, 0, 0, 0)
    total_area = 0
    total_opacity = 0
    min_x = shapes[0]["x"]
    min_y = shapes[0]["y"]
    max_right = shapes[0]["x"] + shapes[0]["w"]
    max_bottom = shapes[0]["y"] + shapes[0]["h"]
    for shape in shapes:
        total_area += shape["w"] * shape["h"]
        total_opacity += shape["opacity"]
        left = shape["x"]
        top = shape["y"]
        right = left + shape["w"]
        bottom = top + shape["h"]
        if left < min_x:
            min_x = left
        if top < min_y:
            min_y = top
        if right > max_right:
            max_right = right
        if bottom > max_bottom:
            max_bottom = bottom
    count = len(shapes)
    bbox_w = max_right - min_x
    bbox_h = max_bottom - min_y
    mean_opacity = total_opacity // count
    return (count, total_area, min_x, min_y, bbox_w, bbox_h, mean_opacity)


def stats_command(state, args):
    """STATS takes no arguments and emits one aggregate row."""
    if args:
        return "ERR SYNTAX"
    values = compute_stats(state["shapes"])
    return "STATS {} {} {} {} {} {} {}".format(*values)
