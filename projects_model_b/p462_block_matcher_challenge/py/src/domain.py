"""Block board entities, deterministic random stream, matches and gravity."""
STATUS_ACTIVE = "ACTIVE"
STATUS_WON = "WON"
STATUS_LOST = "LOST"
MIN_RUN = 3


class RandomStream:
    """Portable 16-bit color stream shared by all language ports."""

    __slots__ = ("state",)

    def __init__(self, seed):
        self.state = seed

    def next_value(self):
        self.state = (self.state * 75 + 74) % 65537
        return self.state


class Board:
    """Square indexed grid with stable matching and refill behavior."""

    __slots__ = ("size", "colors", "grid", "rng")

    def __init__(self, size, colors, seed):
        self.size = size
        self.colors = colors
        self.rng = RandomStream(seed)
        self.grid = [0] * (size * size)
        for index in range(size * size):
            self.grid[index] = self.rng.next_value() % colors
        self.stabilize()

    def index(self, row, col):
        """Return the flat index for an in-board coordinate."""
        return row * self.size + col

    def color_at(self, row, col):
        """Return the current color at a coordinate."""
        return self.grid[self.index(row, col)]

    def swap(self, r1, c1, r2, c2):
        """Exchange two cells in place."""
        a = self.index(r1, c1)
        b = self.index(r2, c2)
        self.grid[a], self.grid[b] = self.grid[b], self.grid[a]

    def find_matches(self):
        """Return unique flat indexes participating in runs of three."""
        size = self.size
        marked = set()
        for row in range(size):
            start = 0
            while start < size:
                end = start
                value = self.grid[row * size + start]
                while end + 1 < size and self.grid[row * size + end + 1] == value:
                    end += 1
                if end - start + 1 >= MIN_RUN:
                    for col in range(start, end + 1):
                        marked.add(row * size + col)
                start = end + 1
        for col in range(size):
            start = 0
            while start < size:
                end = start
                value = self.grid[start * size + col]
                while end + 1 < size and self.grid[(end + 1) * size + col] == value:
                    end += 1
                if end - start + 1 >= MIN_RUN:
                    for row in range(start, end + 1):
                        marked.add(row * size + col)
                start = end + 1
        return marked

    def collapse_and_refill(self, marked):
        """Drop cleared cells, compact each column down, and refill its top."""
        size = self.size
        for col in range(size):
            write_row = size - 1
            for row in range(size - 1, -1, -1):
                pos = row * size + col
                if pos not in marked:
                    self.grid[write_row * size + col] = self.grid[pos]
                    write_row -= 1
            for row in range(write_row, -1, -1):
                self.grid[row * size + col] = self.rng.next_value() % self.colors

    def resolve(self, scoring):
        """Resolve all cascades and return cleared, gain and combo counts."""
        cleared = 0
        gain = 0
        combo = 0
        for _cycle in range(64):
            marked = self.find_matches()
            if not marked:
                break
            combo += 1
            cleared += len(marked)
            if scoring:
                gain += len(marked) * 10 * combo
            self.collapse_and_refill(marked)
        return {"cleared": cleared, "gain": gain, "combo": combo}

    def stabilize(self):
        """Settle generated initial runs without awarding points."""
        self.resolve(False)

    def clone(self):
        """Copy the board and random state for non-mutating trials."""
        copy = object.__new__(Board)
        copy.size = self.size
        copy.colors = self.colors
        copy.grid = list(self.grid)
        copy.rng = RandomStream(self.rng.state)
        return copy
