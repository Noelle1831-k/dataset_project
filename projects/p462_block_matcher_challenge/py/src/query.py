"""Read-only state and cell queries."""

from store import get_cell, in_bounds, status_text


def cell_query(game, r, c):
    if not in_bounds(game, r, c):
        return "ERR BOUNDS"
    color = get_cell(game, r, c)
    return "CELL {} {} {}".format(r, c, color)


def state_query(game):
    return (
        "STATE rows={} cols={} moves={} level={} score={} cleared={} "
        "target={} maxcombo={} status={}"
    ).format(
        game.rows,
        game.cols,
        game.moves,
        game.level,
        game.score,
        game.total_cleared,
        game.target,
        game.max_combo,
        status_text(game),
    )


def board_colors(game):
    colors = []
    for row in game.board:
        for color in row:
            colors.append(color)
    return colors


def dimensions(game):
    return game.rows, game.cols
