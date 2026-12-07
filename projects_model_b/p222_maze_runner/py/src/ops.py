"""Stateful maze operations, policy guards and rollback replay."""

from domain import (DEFAULT_LEVEL, DEFAULT_SIZE, DIRECTIONS, LEVEL_MAX,
                    LEVEL_MIN, SIZE_MAX, SIZE_MIN, exit_cell, manhattan,
                    step_cell)
from journal import COLLECT_EVENT, JournalLog
from lexer import parse_int, reject_unknown_keys
from registry import Registry


def failure(code):
    """Build a non-fatal protocol failure result."""
    return {"ok": False, "lines": ["ERR " + code]}


def success(lines):
    """Build a successful protocol result."""
    return {"ok": True, "lines": lines}


def _read_int(kv, key, fallback, low, high):
    """Decode an optional bounded integer, None when the value is invalid."""
    if key not in kv:
        return fallback
    return parse_int(kv[key], low, high)


class OperationEngine:
    """Owns the board registry and applies every mutating command."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def handle_init(self, kv):
        """Create a fresh level after validating every option."""
        if reject_unknown_keys(kv, ("level", "rows", "cols")):
            return failure("BAD_ARG")
        level = _read_int(kv, "level", DEFAULT_LEVEL, LEVEL_MIN, LEVEL_MAX)
        rows = _read_int(kv, "rows", DEFAULT_SIZE, SIZE_MIN, SIZE_MAX)
        cols = _read_int(kv, "cols", DEFAULT_SIZE, SIZE_MIN, SIZE_MAX)
        if level is None or rows is None or cols is None:
            return failure("BAD_ARG")
        reg = self.registry
        if reg.ready and (reg.steps > 0 or reg.stars > 0):
            return failure("BAD_ARG")
        reg.reset(level, rows, cols)
        self.journal.clear()
        return success([
            "OK INIT level={} rows={} cols={} walls={} stars={}".format(
                level, rows, cols, reg.wall_total, reg.star_total)
        ])

    def handle_move(self, kv):
        """Advance one cardinal step when the target terrain is walkable."""
        if reject_unknown_keys(kv, ("d",)):
            return failure("BAD_ARG")
        reg = self.registry
        if not reg.ready:
            return failure("NO_INIT")
        if reg.finished:
            return failure("FINISHED")
        direction = kv.get("d")
        if direction is None:
            return failure("BAD_ARG")
        direction = direction.upper()
        if direction not in DIRECTIONS:
            return failure("BAD_ARG")
        target_row, target_col = step_cell(reg.row, reg.col, direction)
        if not (0 <= target_row < reg.rows and 0 <= target_col < reg.cols):
            return failure("BOUNDS")
        if reg.is_wall(target_row, target_col):
            return failure("WALL")
        self.journal.record_move(reg.row, reg.col, reg.steps, reg.finished)
        reg.row = target_row
        reg.col = target_col
        reg.steps += 1
        reg.moves += 1
        if (target_row, target_col) == exit_cell(reg.rows, reg.cols):
            reg.finished = True
        star = 1 if reg.has_star(target_row, target_col) else 0
        return success([
            "OK MOVE at={},{} steps={} star={}".format(
                target_row, target_col, reg.steps, star)
        ])

    def handle_collect(self, kv):
        """Pick up the star under the runner and move it out of the index."""
        if reject_unknown_keys(kv, ()):
            return failure("BAD_ARG")
        reg = self.registry
        if not reg.ready:
            return failure("NO_INIT")
        if reg.finished:
            return failure("FINISHED")
        if not reg.has_star(reg.row, reg.col):
            return failure("NO_STAR")
        distance = manhattan((0, 0), (reg.row, reg.col))
        self.journal.record_collect(reg.row, reg.col, reg.stars, distance)
        reg.take_star(reg.row, reg.col)
        reg.stars += 1
        reg.collects += 1
        reg.collected_distances.append(distance)
        return success([
            "OK COLLECT stars={} total={}".format(reg.stars, reg.star_total)
        ])

    def handle_undo(self, kv):
        """Roll back the newest n events, restoring snapshotted fields."""
        if reject_unknown_keys(kv, ("n",)):
            return failure("BAD_ARG")
        reg = self.registry
        if not reg.ready:
            return failure("NO_INIT")
        count = _read_int(kv, "n", None, 1, 2000)
        if count is None:
            return failure("BAD_ARG")
        if count > self.journal.size():
            return failure("UNDO_RANGE")
        for _ in range(count):
            self._replay(self.journal.pop_last())
        reg.undos += 1
        return success(["OK UNDO steps={} undone={}".format(reg.steps, count)])

    def _replay(self, entry):
        """Restore one snapshotted event onto the registry."""
        reg = self.registry
        if entry["kind"] == COLLECT_EVENT:
            reg.stars = entry["stars"]
            reg.collects -= 1
            reg.put_star(entry["row"], entry["col"])
            if reg.collected_distances:
                reg.collected_distances.pop()
            return
        reg.row = entry["row"]
        reg.col = entry["col"]
        reg.steps = entry["steps"]
        reg.finished = entry["finished"]
        reg.moves -= 1
