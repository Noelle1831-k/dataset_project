"""Snapshot history and deterministic rollback replay."""
MAX_FRAMES = 96


class JournalLog:
    """Stores bounded whole-state snapshots for exact inverse operations."""

    def __init__(self, units, battle):
        self.frames = [self._capture(units, battle)]

    @staticmethod
    def _capture(units, battle):
        copied = [unit.copy() for unit in units]
        state = {
            "units": copied,
            "wins": battle["wins"],
            "losses": battle["losses"],
            "total_score": battle["total_score"],
            "best_score": battle["best_score"],
            "last_wave": battle["last_wave"],
        }
        return state

    def commit(self, units, battle):
        """Record a post-mutation frame, dropping the oldest on overflow."""
        self.frames.append(self._capture(units, battle))
        if len(self.frames) > MAX_FRAMES:
            self.frames.pop(0)

    def rollback(self, steps):
        """Restore N frames back and return the restored state snapshot."""
        if steps < 1 or steps >= len(self.frames):
            return None
        target = len(self.frames) - 1 - steps
        state = self.frames[target]
        restored_units = [unit.copy() for unit in state["units"]]
        restored_battle = {
            "wins": state["wins"],
            "losses": state["losses"],
            "total_score": state["total_score"],
            "best_score": state["best_score"],
            "last_wave": state["last_wave"],
        }
        self.frames = self.frames[: target + 1]
        return {"units": restored_units, "battle": restored_battle}

    def depth(self):
        """Number of reachable rollback steps."""
        return len(self.frames) - 1
