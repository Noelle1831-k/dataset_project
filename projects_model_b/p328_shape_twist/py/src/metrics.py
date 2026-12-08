"""Integer fit statistics and canonical output line formatters."""

import search


def evaluate(mask, shapes, placed):
    """Compute exact coverage metrics and the clamped basis-point score."""
    target_cells = search.scan_silhouette(mask)
    target = len(target_cells)
    occupied = search.collect_cells(shapes)
    covered = 0
    for cell in target_cells:
        if cell in occupied:
            covered += 1
    overshoot = 0
    for cell in occupied:
        if cell not in target_cells:
            overshoot += 1
    missing = target - covered
    raw = 1000 * covered - 600 * overshoot - 200 * missing
    score = 0 if raw <= 0 else min(1000, raw // target)
    solved = 1 if covered == target and overshoot == 0 and missing == 0 else 0
    return "OK EVAL score=%d covered=%d target=%d overshoot=%d missing=%d placed=%d solved=%d" % (
        score, covered, target, overshoot, missing, placed, solved)


def shape_line(shape):
    return "SHAPE id=%s kind=%s rot=%d flip=%d x=%d y=%d cells=%d" % (
        shape["id"], shape["kind"], shape["rot"], shape["flip"],
        shape["x"], shape["y"], shape["n"])


def render_state(rows, cols, mask, shapes, turn, history):
    """Render aggregate state followed by a sorted piece inventory."""
    lines = ["STATE rows=%d cols=%d target=%d placed=%d turn=%d history=%d" % (
        rows, cols, len(search.scan_silhouette(mask)), len(shapes), turn, history)]
    for shape in shapes:
        lines.append(shape_line(shape))
    return lines
