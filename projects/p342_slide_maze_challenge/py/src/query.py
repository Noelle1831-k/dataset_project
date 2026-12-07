"""State inspection and cell counting queries."""


def count_cells(level, wanted):
    total = 0
    for row in level.grid:
        for ch in row:
            if ch == wanted:
                total += 1
    return total


def state_line(level):
    stars_left = count_cells(level, "*")
    traps_left = count_cells(level, "T")
    fields = [
        "STATE",
        level.id,
        level.status,
        str(level.moves),
        str(level.score),
        str(level.stars),
        str(level.traps),
        str(level.px),
        str(level.py),
        str(stars_left),
        str(traps_left),
    ]
    return " ".join(fields)
