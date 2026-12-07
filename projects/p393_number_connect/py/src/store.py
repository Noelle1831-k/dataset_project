MAX_DIM = 20
MAX_CELLS = 400


class Store:
    def __init__(self):
        self.initialized = False
        self.rows = 0
        self.cols = 0
        self.target = 0
        self.cells = []
        self.path = []

    def reset(self, rows, cols, target):
        self.initialized = True
        self.rows = rows
        self.cols = cols
        self.target = target
        self.cells = [[0 for _ in range(cols)] for _ in range(rows)]
        self.path = []

    def in_bounds(self, r, c):
        if not self.initialized:
            return False
        return 1 <= r <= self.rows and 1 <= c <= self.cols

    def get(self, r, c):
        if not self.in_bounds(r, c):
            return 0
        return self.cells[r - 1][c - 1]

    def put(self, r, c, value):
        if not self.in_bounds(r, c):
            return False
        self.cells[r - 1][c - 1] = value
        return True

    def path_contains(self, r, c):
        for pos in self.path:
            if pos[0] == r and pos[1] == c:
                return True
        return False

    def path_last(self):
        if len(self.path) == 0:
            return None
        return self.path[-1]

    def push_path(self, r, c):
        if len(self.path) >= MAX_CELLS:
            return False
        self.path.append((r, c))
        return True

    def pop_path(self):
        if len(self.path) == 0:
            return None
        return self.path.pop()

    def path_sum(self):
        total = 0
        for pos in self.path:
            total += self.get(pos[0], pos[1])
        return total

    def clear(self):
        self.initialized = False
        self.rows = 0
        self.cols = 0
        self.target = 0
        self.cells = []
        self.path = []
