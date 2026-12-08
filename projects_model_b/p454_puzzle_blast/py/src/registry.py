"""Indexed board repository and aggregate lookups over a GameState."""


class Registry:
    """Read-oriented facade that keeps board access out of command routing."""

    def __init__(self, state):
        self.state = state

    def cell(self, x, y):
        """Return a board color id for a validated coordinate."""
        return self.state.board[y][x]

    def count_color(self, color):
        """Count live cells of a color with a straightforward row scan."""
        total = 0
        for row in self.state.board:
            for value in row:
                if value == color:
                    total += 1
        return total

    def cells(self):
        """Return the configured number of playable cells."""
        return self.state.width * self.state.height

    def basis_points(self, count):
        """Convert a cell count into exact integer basis points."""
        total = self.cells()
        if total == 0:
            return 0
        return count * 10000 // total

    def cleared_count(self, color):
        """Read the cumulative clear counter for a palette color."""
        return self.state.cleared.get(color, 0)

    def rows(self):
        """Yield zero-based row number and a copied row of colors."""
        for index, row in enumerate(self.state.board):
            yield index, row[:]

    def palette(self):
        """Return all configured colors in numeric order."""
        return list(range(1, self.state.colors + 1))
