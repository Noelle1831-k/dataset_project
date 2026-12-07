"""Level containers and initialization invariants."""


class Level:
    def __init__(self, ident, rows, cols, cells):
        self.id = ident
        self.rows = rows
        self.cols = cols
        self.grid = [list(row) for row in cells]
        self.px = 0
        self.py = 0
        self.status = "PLAYING"
        self.moves = 0
        self.score = 0
        self.stars = 0
        self.traps = 0
        self.history = []


class Store:
    def __init__(self):
        self.levels = []
        self.max_levels = 50

    def find(self, ident):
        for level in self.levels:
            if level.id == ident:
                return level
        return None

    def count(self):
        return len(self.levels)

    def add(self, ident, rows, cols, cells):
        if self.find(ident) is not None:
            return "EXISTS"
        if len(self.levels) >= self.max_levels:
            return "LIMIT"
        players = 0
        exits = 0
        px = 0
        py = 0
        for y in range(rows):
            for x in range(cols):
                ch = cells[y][x]
                if ch == "P":
                    players += 1
                    px = x
                    py = y
                elif ch == "E":
                    exits += 1
        if players != 1 or exits != 1:
            return "BAD_LEVEL"
        level = Level(ident, rows, cols, cells)
        level.px = px
        level.py = py
        self.levels.append(level)
        return None

    def delete(self, ident):
        level = self.find(ident)
        if level is None:
            return False
        self.levels.remove(level)
        return True
