"""Indexed in-memory repository for staged and committed puzzle pieces."""
from lexer import InputError
from domain import STAGED, PLAYED, ANY

MAX_PIECES = 1000


class Registry:
    """Piece repository with id and occupied-cell indexes."""

    def __init__(self):
        self.rows = 0
        self.cols = 0
        self._items = {}
        self._order = []
        self._cells = {}

    def reset(self, rows, cols):
        """Clear all pieces and set the active board dimensions."""
        self.rows = rows
        self.cols = cols
        self._items = {}
        self._order = []
        self._cells = {}

    def add(self, piece):
        """Insert a unique staged piece, preserving insertion order."""
        if piece.piece_id in self._items:
            raise InputError("DUP_ID")
        if len(self._order) >= MAX_PIECES:
            raise InputError("CAPACITY")
        self._items[piece.piece_id] = piece
        self._order.append(piece.piece_id)

    def find(self, piece_id):
        """Find a piece by id, or return None."""
        return self._items.get(piece_id)

    def pieces(self):
        """Return insertion-ordered pieces for scanning and aggregation."""
        return [self._items[piece_id] for piece_id in self._order]

    def cell_owner(self, x, y):
        """Return the committed piece id occupying a cell, if any."""
        return self._cells.get((x, y))

    def reserve(self, piece):
        """Claim a board cell for a committed piece."""
        if (piece.x, piece.y) in self._cells:
            raise InputError("OCCUPIED")
        piece.status = PLAYED
        self._cells[(piece.x, piece.y)] = piece.piece_id

    def release(self, piece):
        """Return a committed piece's cell to the free pool."""
        current = self._cells.get((piece.x, piece.y))
        if current == piece.piece_id:
            del self._cells[(piece.x, piece.y)]
        piece.status = STAGED
        piece.played_tick = 0

    def status_count(self, status):
        """Count pieces filtered by status, with ANY counting all."""
        if status == ANY:
            return len(self._order)
        return sum(1 for piece in self.pieces() if piece.status == status)

    def played_count(self):
        """Count committed cells rather than scanning every piece."""
        return len(self._cells)

    def aggregate_values(self):
        """Return total, minimum, and maximum staged/committed values."""
        values = [piece.value for piece in self.pieces()]
        if not values:
            return 0, 0, 0
        return sum(values), min(values), max(values)
