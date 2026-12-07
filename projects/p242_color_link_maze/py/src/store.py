"""Board, anchor and link containers with index helpers."""

from parser import MAX_ANCHORS, MAX_COLOR, MAX_PATH


class Store:
    """Whole mutable game state for one maze."""

    def __init__(self):
        self.rows = 0
        self.cols = 0
        self.inited = False
        self.cells = []
        self.anchors = []
        self.links = []
        self.history = []

    def reset(self, rows, cols):
        self.rows = rows
        self.cols = cols
        self.inited = True
        self.cells = [0] * (rows * cols)
        self.anchors = []
        self.links = []
        self.history = []
        for color in range(MAX_COLOR + 1):
            self.links.append(None)

    def index(self, r, c):
        return (r - 1) * self.cols + (c - 1)

    def get(self, r, c):
        return self.cells[self.index(r, c)]

    def put(self, r, c, color):
        self.cells[self.index(r, c)] = color

    def anchor_count(self, color):
        total = 0
        for entry in self.anchors:
            if entry[0] == color:
                total += 1
        return total

    def add_anchor(self, color, r, c):
        if len(self.anchors) >= MAX_ANCHORS:
            return False
        if self.anchor_count(color) >= 2:
            return False
        self.anchors.append([color, r, c])
        return True

    def remove_anchor(self, color, r, c):
        for i in range(len(self.anchors)):
            entry = self.anchors[i]
            if entry[0] == color and entry[1] == r and entry[2] == c:
                del self.anchors[i]
                return True
        return False

    def anchors_of(self, color):
        out = []
        for entry in self.anchors:
            if entry[0] == color:
                out.append((entry[1], entry[2]))
        return out

    def has_link(self, color):
        return self.links[color] is not None

    def set_link(self, color, cells):
        self.links[color] = list(cells)

    def clear_link(self, color):
        self.links[color] = None

    def link_len(self, color):
        cells = self.links[color]
        if cells is None:
            return 0
        return len(cells)

    def covered(self):
        total = 0
        for value in self.cells:
            if value != 0:
                total += 1
        return total

    def color_cells(self, color):
        out = []
        for r in range(1, self.rows + 1):
            for c in range(1, self.cols + 1):
                if self.get(r, c) == color:
                    out.append((r, c))
        return out

    def push_history(self, entry):
        if len(self.history) >= MAX_PATH:
            del self.history[0]
        self.history.append(entry)

    def pop_history(self):
        if not self.history:
            return None
        return self.history.pop()
