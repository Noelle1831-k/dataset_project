"""Stateful placement and rollback policies for Tile Placer."""

from domain import Placement, pattern_points, placement_points, normalize_tile
from lexer import decode_int, allow_only, require_keys, in_range


class OperationEngine:
    """Apply validated commands while preserving journal invariants."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def place(self, fields):
        """Validate, score and commit one turn-ordered placement."""
        self.registry.ensure_ready()
        allow_only(fields, {"player", "tile", "row", "col"})
        require_keys(fields, ("player", "tile", "row", "col"))
        player = decode_int(fields, "player")
        row = decode_int(fields, "row")
        col = decode_int(fields, "col")
        in_range(player, 1, self.registry.player_count)
        in_range(row, 0, self.registry.rows - 1)
        in_range(col, 0, self.registry.cols - 1)
        try:
            tile = normalize_tile(fields["tile"])
        except ValueError:
            raise ValueError("TILE")
        if player != self.registry.turn:
            raise ValueError("TURN")
        if self.registry.cell(row, col) is not None:
            raise ValueError("OCCUPIED")
        adjacent = self.registry.adjacent(row, col)
        horizontal = 1 + self.registry.run_length(row, col, 0, -1, tile)
        horizontal += self.registry.run_length(row, col, 0, 1, tile)
        vertical = 1 + self.registry.run_length(row, col, -1, 0, tile)
        vertical += self.registry.run_length(row, col, 1, 0, tile)
        points = placement_points(tile, adjacent, horizontal, vertical)
        self.journal.record(self.registry, "PLACE", f"player={player}")
        placement = Placement(player, tile, row, col, points)
        self.registry.add_placement(placement)
        self.registry.turn = player % self.registry.player_count + 1
        return {
            "placement": placement,
            "points": points,
            "score": self.registry.player(player).score,
            "turn": self.registry.turn,
            "filled": self.registry.filled(),
        }

    def remove(self, fields):
        """Remove a cell and reverse exactly the score it contributed."""
        self.registry.ensure_ready()
        allow_only(fields, {"row", "col"})
        require_keys(fields, ("row", "col"))
        row = decode_int(fields, "row")
        col = decode_int(fields, "col")
        in_range(row, 0, self.registry.rows - 1)
        in_range(col, 0, self.registry.cols - 1)
        placement = self.registry.cell(row, col)
        if placement is None:
            raise ValueError("EMPTY")
        self.journal.record(self.registry, "REMOVE", f"row={row} col={col}")
        removed = self.registry.drop_placement(row, col)
        state = self.registry.player(removed.player)
        return {
            "placement": removed,
            "score": state.score,
            "filled": self.registry.filled(),
        }

    def rollback(self, fields):
        """Rewind journal entries without weakening the retained history."""
        self.registry.ensure_ready()
        allow_only(fields, {"steps"})
        steps = decode_int(fields, "steps")
        if steps < 0 or steps > self.journal.count():
            raise ValueError("RANGE")
        done = self.journal.rollback(self.registry, steps)
        return {"steps": done, "entries": self.journal.count()}

    def place_points_preview(self, tile, horizontal, vertical, adjacent):
        """Expose the pure scoring composition for component-level checks."""
        return placement_points(tile, adjacent, horizontal, vertical)

    def line_bonus_preview(self, horizontal, vertical):
        """Expose pattern-only scoring for focused domain callers."""
        return pattern_points(horizontal, vertical)
