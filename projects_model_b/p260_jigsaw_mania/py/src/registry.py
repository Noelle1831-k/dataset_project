"""Indexed board repository with lookup and aggregate counters."""
from domain import STATUS_COMPLETE


class Registry:
    """A dictionary-backed repository preserving sorted query views."""

    def __init__(self):
        self._items = {}

    def add(self, board):
        """Insert a board, returning False when the identifier is taken."""
        if board.board_id in self._items:
            return False
        self._items[board.board_id] = board
        return True

    def get(self, board_id):
        """Look up a board without raising for missing identifiers."""
        return self._items.get(board_id)

    def require(self, board_id):
        """Look up a board, raising KeyError when it is absent."""
        board = self._items.get(board_id)
        if board is None:
            raise KeyError(board_id)
        return board

    def remove(self, board_id):
        """Delete a board, returning False when it is absent."""
        if board_id not in self._items:
            return False
        del self._items[board_id]
        return True

    def all_boards(self):
        """Return every board ordered by identifier."""
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        """Return the number of live boards."""
        return len(self._items)

    def completed_count(self):
        """Return the number of fully placed boards."""
        total = 0
        for board in self._items.values():
            if board.status() == STATUS_COMPLETE:
                total += 1
        return total

    def snapshot(self):
        """Capture an independent copy of the whole repository."""
        return {key: board.clone() for key, board in self._items.items()}

    def restore(self, snapshot):
        """Replace repository contents with a cloned snapshot."""
        self._items = {key: board.clone() for key, board in snapshot.items()}
