"""Aggregate statistics, integer means and grid report rendering."""

from ranking import histogram, rank_line


def summarize(canvas):
    filled = 0
    total = 0
    for value in canvas.cells:
        if value != 0:
            filled += 1
            total += value
    empty = len(canvas.cells) - filled
    if filled > 0:
        mean = total // filled
    else:
        mean = 0
    return {
        "filled": filled,
        "empty": empty,
        "total": total,
        "mean": mean,
        "colors": len(histogram(canvas)),
    }


def render_grid(canvas):
    lines = []
    for y in range(canvas.height):
        row = []
        for x in range(canvas.width):
            row.append(str(canvas.get(x, y)))
        lines.append("".join(row))
    return lines


def stats_lines(canvas):
    if canvas is None:
        return ["ERR NOINIT"]
    stats = summarize(canvas)
    lines = [
        "STATS filled=%d empty=%d colors=%d sum=%d mean=%d"
        % (stats["filled"], stats["empty"], stats["colors"], stats["total"], stats["mean"]),
        rank_line(histogram(canvas)),
        "GRID",
    ]
    lines.extend(render_grid(canvas))
    return lines
