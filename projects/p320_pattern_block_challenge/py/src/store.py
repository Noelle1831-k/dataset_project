"""State containers, scaled polyomino geometry and board indexing."""

BASE_SHAPES = {
    "SQ": ((0, 0), (1, 0), (0, 1), (1, 1)),
    "LN": ((0, 0), (1, 0), (2, 0)),
    "L": ((0, 0), (0, 1), (0, 2), (1, 2)),
    "T": ((0, 0), (1, 0), (2, 0), (1, 1)),
    "Z": ((0, 0), (1, 0), (1, 1), (2, 1)),
}
MAX_DIM = 40
MAX_PIECES = 512


class Piece:
    def __init__(self, block_id, shape, size):
        self.id = block_id
        self.shape = shape
        self.size = size
        self.x = -1
        self.y = -1
        self.rot = 0
        self.placed = False

    def clone(self):
        copy = Piece(self.id, self.shape, self.size)
        copy.x = self.x
        copy.y = self.y
        copy.rot = self.rot
        copy.placed = self.placed
        return copy


class AppState:
    def __init__(self):
        self.initialized = False
        self.width = 0
        self.height = 0
        self.board = []
        self.pieces = {}
        self.history = []

    def reset(self, width, height):
        self.initialized = True
        self.width = width
        self.height = height
        self.board = [0] * (width * height)
        self.pieces = {}
        self.history = []


def rotated_shape(shape, rot):
    points = list(BASE_SHAPES[shape])
    for _ in range(rot % 4):
        points = [(py, -px) for px, py in points]
    min_x = min(px for px, py in points)
    min_y = min(py for px, py in points)
    return [(px - min_x, py - min_y) for px, py in points]


def piece_cell_count(piece):
    return len(BASE_SHAPES[piece.shape]) * piece.size * piece.size


def piece_cells(piece, origin_x, origin_y, rot):
    cells = []
    base = rotated_shape(piece.shape, rot)
    for base_x, base_y in base:
        for dy in range(piece.size):
            for dx in range(piece.size):
                cells.append((origin_x + base_x * piece.size + dx,
                              origin_y + base_y * piece.size + dy))
    return cells


def find_piece(state, block_id):
    return state.pieces.get(block_id)


def board_get(state, x, y):
    return state.board[y * state.width + x]


def board_set(state, x, y, value):
    state.board[y * state.width + x] = value


def clear_piece(state, piece):
    if not piece.placed:
        return 0
    cells = piece_cells(piece, piece.x, piece.y, piece.rot)
    for x, y in cells:
        board_set(state, x, y, 0)
    return len(cells)


def mark_piece(state, piece):
    cells = piece_cells(piece, piece.x, piece.y, piece.rot)
    for x, y in cells:
        board_set(state, x, y, 1)
    return len(cells)


def cells_fit(state, cells):
    for x, y in cells:
        if x < 0 or y < 0 or x >= state.width or y >= state.height:
            return False
        if board_get(state, x, y) != 0:
            return False
    return True
