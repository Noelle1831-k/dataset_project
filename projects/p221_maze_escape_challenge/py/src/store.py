"""Entity containers and deterministic perfect-maze construction."""

SIZES = (11, 15, 19, 23, 27)
DELTAS = {"N": (-1, 0), "S": (1, 0), "E": (0, 1), "W": (0, -1)}


class Run:
    def __init__(self, run_id, level, ticks, moves):
        self.run_id = run_id
        self.level = level
        self.ticks = ticks
        self.moves = moves


class Maze:
    def __init__(self, level):
        self.level = level
        self.rows = SIZES[level - 1]
        self.cols = self.rows
        self.grid = [["#" for _ in range(self.cols)] for _ in range(self.rows)]
        self.start = (1, 1)
        self.exit = (self.rows - 2, self.cols - 2)
        self.carve()

    def carve(self):
        """Iterative depth-first carving with a level-dependent scan order."""
        row, col = self.start
        self.grid[row][col] = "."
        stack = [(row, col)]
        order = [(0, -1), (-1, 0), (0, 1), (1, 0)]
        rotation = (self.level - 1) % len(order)
        while len(stack) > 0:
            row, col = stack[-1]
            found = (-1, -1)
            for step in range(len(order)):
                dr, dc = order[(step + rotation) % len(order)]
                nr = row + dr * 2
                nc = col + dc * 2
                if nr <= 0 or nr >= self.rows - 1 or nc <= 0 or nc >= self.cols - 1:
                    continue
                if self.grid[nr][nc] != "#":
                    continue
                found = (nr, nc, dr, dc)
                break
            if found[0] < 0:
                stack.pop()
                continue
            nr, nc, dr, dc = found
            self.grid[row + dr][col + dc] = "."
            self.grid[nr][nc] = "."
            stack.append((nr, nc))
        self.grid[self.exit[0]][self.exit[1]] = "."


class Game:
    def __init__(self):
        self.levels = [Maze(level) for level in range(1, 6)]
        self.level = 0
        self.row = 0
        self.col = 0
        self.ticks = 0
        self.moves = 0
        self.completed = False
        self.active = False
        self.runs = []
        self.history = []

    def maze(self):
        if not self.active:
            return None
        return self.levels[self.level - 1]

    def cell_char(self, row, col):
        maze = self.maze()
        if maze is None:
            return "#"
        if row == self.row and col == self.col:
            return "P"
        if row == maze.exit[0] and col == maze.exit[1]:
            return "X"
        if row == maze.start[0] and col == maze.start[1]:
            return "S"
        return maze.grid[row][col]


def snapshot(game):
    return {
        "level": game.level,
        "row": game.row,
        "col": game.col,
        "ticks": game.ticks,
        "moves": game.moves,
        "completed": game.completed,
        "active": game.active,
        "runs": len(game.runs),
    }


def restore(game, saved):
    game.level = saved["level"]
    game.row = saved["row"]
    game.col = saved["col"]
    game.ticks = saved["ticks"]
    game.moves = saved["moves"]
    game.completed = saved["completed"]
    game.active = saved["active"]
    del game.runs[saved["runs"]:]
