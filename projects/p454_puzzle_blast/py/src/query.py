"""Read-only row, column, cell, color-count and coordinate queries."""


def _check_cell(game, row, col):
    return 0 <= row < game["n"] and 0 <= col < game["n"]


def query_row(game, row):
    if not _check_cell(game, row, 0):
        return None
    cells = game["board"][row]
    text = " ".join(str(value) for value in cells)
    return "ROW " + str(row) + " " + text


def query_col(game, col):
    if not _check_cell(game, 0, col):
        return None
    values = [game["board"][row][col] for row in range(game["n"])]
    text = " ".join(str(value) for value in values)
    return "COL " + str(col) + " " + text


def query_cell(game, row, col):
    if not _check_cell(game, row, col):
        return None
    return "CELL " + str(row) + " " + str(col) + " " + str(game["board"][row][col])


def count_color(game, color):
    if color < 0 or color >= game["colors"]:
        return None
    total = 0
    for row in game["board"]:
        total += row.count(color)
    return total


def find_color(game, color):
    if color < 0 or color >= game["colors"]:
        return None
    lines = []
    for row in range(game["n"]):
        for col in range(game["n"]):
            if game["board"][row][col] == color:
                lines.append("F " + str(row) + " " + str(col))
    return lines
