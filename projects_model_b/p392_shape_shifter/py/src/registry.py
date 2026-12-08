"""Indexed piece repository and board occupancy helpers."""

from domain import DomainError


class Registry:
    """A deterministic id-indexed collection of pieces."""

    def __init__(self):
        self.items = {}

    def clear(self):
        """Drop every live piece."""
        self.items = {}

    def size(self):
        """Number of registered pieces."""
        return len(self.items)

    def contains(self, ident):
        """Whether an identifier is present."""
        return ident in self.items

    def get(self, ident):
        """Fetch a piece or raise a not-found protocol error."""
        piece = self.items.get(ident)
        if piece is None:
            raise DomainError("ID")
        return piece

    def add(self, piece):
        """Insert a unique piece."""
        if piece.id in self.items:
            raise DomainError("DUP")
        self.items[piece.id] = piece

    def replace(self, piece):
        """Replace an existing piece after validation."""
        if piece.id not in self.items:
            raise DomainError("NOT_FOUND")
        self.items[piece.id] = piece

    def remove(self, ident):
        """Delete a piece and return it."""
        if ident not in self.items:
            raise DomainError("NOT_FOUND")
        return self.items.pop(ident)

    def owner_at(self, x, y, ignore=None):
        """Return a piece occupying (x, y), excluding one id."""
        for piece in self.items.values():
            if piece.id != ignore and piece.x == x and piece.y == y:
                return piece
        return None

    def ordered(self):
        """Stable id order for aggregate calculations."""
        return [self.items[key] for key in sorted(self.items)]

    def clone(self):
        """Copy the repository without sharing piece objects."""
        copy = Registry()
        copy.items = {key: value.clone() for key, value in self.items.items()}
        return copy
