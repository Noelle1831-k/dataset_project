class Piece:
    def __init__(self, pid, kind, size, rot=0, placed=False, x=0, y=0):
        self.pid = pid
        self.kind = kind
        self.size = size
        self.rot = rot
        self.placed = placed
        self.x = x
        self.y = y

    def clone(self):
        return Piece(self.pid, self.kind, self.size,
                     self.rot, self.placed, self.x, self.y)


class Game:
    def __init__(self):
        self.initialized = False
        self.width = 0
        self.height = 0
        self.target = []
        self.pieces = {}
        self.undo_stack = []

    def reset(self, width, height, mask):
        self.initialized = True
        self.width = width
        self.height = height
        self.target = []
        for y in range(height):
            row = []
            for x in range(width):
                row.append(mask[y * width + x] == "1")
            self.target.append(row)
        self.pieces = {}
        self.undo_stack = []


def shape_cells(kind, size, rot):
    cells = []
    turn = rot % 4
    if kind == "S":
        for dy in range(size):
            for dx in range(size):
                cells.append((dx, dy))
    elif kind == "T":
        for dy in range(size):
            for dx in range(dy + 1):
                if turn == 0:
                    point = (dx, dy)
                elif turn == 1:
                    point = (dy, size - 1 - dx)
                elif turn == 2:
                    point = (size - 1 - dx, size - 1 - dy)
                else:
                    point = (size - 1 - dy, dx)
                cells.append(point)
    else:
        center = (size - 1) // 2
        radius = center
        for dy in range(size):
            for dx in range(size):
                if abs(dx - center) + abs(dy - center) <= radius:
                    cells.append((dx, dy))
    return cells


def piece_cells(piece):
    local = shape_cells(piece.kind, piece.size, piece.rot)
    return [(piece.x + dx, piece.y + dy) for dx, dy in local]


def in_board(game, x, y):
    return 0 <= x < game.width and 0 <= y < game.height


def occupied_map(game, ignore_id=None):
    marks = {}
    for pid in sorted(game.pieces):
        piece = game.pieces[pid]
        if not piece.placed or pid == ignore_id:
            continue
        for cell in piece_cells(piece):
            marks[cell] = pid
    return marks


def validate_placement(game, piece, x, y, rot):
    if x < 0 or y < 0 or x + piece.size > game.width:
        return "ERR BOUNDS"
    if y + piece.size > game.height:
        return "ERR BOUNDS"
    marks = occupied_map(game, piece.pid)
    for dx, dy in shape_cells(piece.kind, piece.size, rot):
        cell = (x + dx, y + dy)
        if not in_board(game, cell[0], cell[1]):
            return "ERR BOUNDS"
        if cell in marks:
            return "ERR COLLISION"
    return "OK"


def target_hit_count(game, cells):
    total = 0
    for x, y in cells:
        if in_board(game, x, y) and game.target[y][x]:
            total += 1
    return total


def clone_piece_map(pieces):
    copied = {}
    for pid in sorted(pieces):
        copied[pid] = pieces[pid].clone()
    return copied
