"""Indexed board repository: arrows, walls, walker position and counters."""

from domain import MAX_ARROWS, RUNNING, valid_cell


class Registry:
    """Mutable board state with O(1) arrow lookup and snapshot support."""

    def __init__(self):
        self.active = False
        self.size = 0
        self.start = (0, 0)
        self.goal = (0, 0)
        self.pos = (0, 0)
        self.ticks = 0
        self.steps = 0
        self.status = RUNNING
        self.arrows = {}
        self.walls = set()

    def reset(self, size, start, goal):
        """Install a fresh empty board and clear all counters."""
        self.active = True
        self.size = size
        self.start = start
        self.goal = goal
        self.pos = start
        self.ticks = 0
        self.steps = 0
        self.status = RUNNING
        self.arrows = {}
        self.walls = set()

    def in_bounds(self, x, y):
        return valid_cell(self.size, x, y)

    def arrow_at(self, x, y):
        """Lookup helper returning the arrow occupying a cell, or None."""
        for arrow in self.arrows.values():
            if arrow.x == x and arrow.y == y:
                return arrow
        return None

    def add_arrow(self, arrow):
        if len(self.arrows) >= MAX_ARROWS:
            return False
        self.arrows[arrow.ident] = arrow
        return True

    def remove_arrow(self, ident):
        return self.arrows.pop(ident, None)

    def arrow_count(self):
        return len(self.arrows)

    def wall_count(self):
        return len(self.walls)

    def sorted_arrows(self):
        """Deterministic (id asc) arrow listing used by readers."""
        return sorted(self.arrows.values(), key=lambda a: a.ident)

    def snapshot(self):
        """Deep enough copy of the full board for the rollback journal."""
        return {
            "active": self.active,
            "size": self.size,
            "start": self.start,
            "goal": self.goal,
            "pos": self.pos,
            "ticks": self.ticks,
            "steps": self.steps,
            "status": self.status,
            "arrows": {k: (a.x, a.y, a.dir) for k, a in self.arrows.items()},
            "walls": set(self.walls),
        }

    def restore(self, snap):
        """Re-install a snapshot produced by snapshot()."""
        from domain import Arrow

        self.active = snap["active"]
        self.size = snap["size"]
        self.start = snap["start"]
        self.goal = snap["goal"]
        self.pos = snap["pos"]
        self.ticks = snap["ticks"]
        self.steps = snap["steps"]
        self.status = snap["status"]
        self.walls = set(snap["walls"])
        self.arrows = {}
        for ident, cell in snap["arrows"].items():
            self.arrows[ident] = Arrow(ident, cell[0], cell[1], cell[2])
        return self
