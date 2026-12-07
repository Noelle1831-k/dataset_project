"""Static maze entities, terrain predicates and integer geometry helpers."""

LEVEL_MIN = 1
LEVEL_MAX = 9
SIZE_MIN = 3
SIZE_MAX = 21
DEFAULT_LEVEL = 1
DEFAULT_SIZE = 9

OPEN = "open"
WALL = "wall"
STAR = "star"

DIRECTIONS = {"N": (-1, 0), "S": (1, 0), "W": (0, -1), "E": (0, 1)}
KINDS = ("star", "wall", "open")
SORTS = ("dist", "row", "col")


def in_bounds(rows, cols, row, col):
    """Bounds guard shared by terrain builders, moves and queries."""
    return 0 <= row < rows and 0 <= col < cols


def is_wall_cell(level, row, col):
    """Deterministic wall predicate; independent of player progress."""
    return (row * 7 + col * 13 + level * 11) % 17 == 0


def is_star_cell(level, row, col):
    """Deterministic star predicate; stars sit on non-wall terrain only."""
    return (row * 5 + col * 3 + level * 7) % 23 == 0


def exit_cell(rows, cols):
    """The fixed bottom-right exit of the current board."""
    return rows - 1, cols - 1


def step_cell(row, col, direction):
    """Apply one cardinal delta, returning the untouched origin on bad dirs."""
    delta = DIRECTIONS.get(direction)
    if delta is None:
        return row, col
    return row + delta[0], col + delta[1]


def manhattan(origin, target):
    """Non-negative Manhattan distance as an exact integer."""
    return abs(origin[0] - target[0]) + abs(origin[1] - target[1])


def build_grid(level, rows, cols):
    """Materialise a nested char-free grid of cell kinds for one level."""
    grid = []
    for row in range(rows):
        line = []
        for col in range(cols):
            if (row, col) == (0, 0) or (row, col) == exit_cell(rows, cols):
                line.append(OPEN)
            elif is_wall_cell(level, row, col):
                line.append(WALL)
            else:
                line.append(STAR if is_star_cell(level, row, col) else OPEN)
        grid.append(line)
    return grid


def cell_kind(grid, row, col):
    """Safe grid accessor returning None outside the board."""
    if not in_bounds(len(grid), len(grid[0]), row, col):
        return None
    return grid[row][col]


def collectable_star(grid, row, col):
    """True when the runner stands on a still-uncollected star."""
    return cell_kind(grid, row, col) == STAR
