"""Board entities, puzzle constants and invariant helpers."""

EMPTY = "EMPTY"
BLOCK = "BLOCK"
PLAYER = "PLAYER"
EXIT_TILE = "EXIT"
WALL = "WALL"

ONGOING = "ONGOING"
ESCAPED = "ESCAPED"

MIN_SIZE = 3
MAX_SIZE = 25
MAX_BLOCKS = 120
MAX_UNDO = 10
MAX_RADIUS = 50
MAX_TOP = 20

DIRECTIONS = {
    "U": (-1, 0), "UP": (-1, 0),
    "D": (1, 0), "DOWN": (1, 0),
    "L": (0, -1), "LEFT": (0, -1),
    "R": (0, 1), "RIGHT": (0, 1),
}


class Board:
    """Mutable game state excluding the indexed block registry."""

    def __init__(self, width, height, start, exit_pos):
        self.width = width
        self.height = height
        self.start = start
        self.exit = exit_pos
        self.player = start
        self.status = ONGOING
        self.moves = 0
        self.pushes = 0
        self.undos = 0
        self.shifts = 0

    def clone(self):
        """Return an independent copy used by journal snapshots."""
        copy = Board(self.width, self.height, self.start, self.exit)
        copy.player = self.player
        copy.status = self.status
        copy.moves = self.moves
        copy.pushes = self.pushes
        copy.undos = self.undos
        copy.shifts = self.shifts
        return copy


def in_bounds(board, row, col):
    """Check rectangular board bounds."""
    return 0 <= row < board.height and 0 <= col < board.width


def direction_delta(text):
    """Resolve short or long direction names to a row/column delta."""
    return DIRECTIONS.get(text.upper())


def snap_to_exit(board):
    """Update status after the player finishes a movement."""
    if board.player == board.exit:
        board.status = ESCAPED
    else:
        board.status = ONGOING


def metric_distance(board):
    """Unsigned Manhattan distance from the player to the exit."""
    return abs(board.player[0] - board.exit[0]) + abs(board.player[1] - board.exit[1])


def validate_coord(board, row, col):
    """Return an error code when a coordinate is unusable as a block cell."""
    if not in_bounds(board, row, col):
        return "BOUNDS"
    if (row, col) == board.start:
        return "START_OCCUPIED"
    if (row, col) == board.exit:
        return "EXIT_OCCUPIED"
    return None
