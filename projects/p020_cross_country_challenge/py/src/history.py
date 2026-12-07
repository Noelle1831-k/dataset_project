"""Bounded snapshot history and inverse-state replay."""

from parser import parse_int

MAX_HISTORY = 1024


class History:
    __slots__ = ("snapshots",)

    def __init__(self):
        self.snapshots = []

    def depth(self):
        return len(self.snapshots)

    def push(self, race):
        if len(self.snapshots) >= MAX_HISTORY:
            return False
        self.snapshots.append(race.clone())
        return True

    def undo(self, race, args):
        if len(args) != 1:
            return "ERR ARG_COUNT", None
        count = parse_int(args[0], -1000000, 1000000)
        if count is None:
            return "ERR TYPE", None
        if count < 1 or count > len(self.snapshots):
            return "ERR UNDO_RANGE", None
        target = self.snapshots[-count]
        del self.snapshots[-count:]
        restored = target
        depth = len(self.snapshots)
        if not restored.initialized:
            return "OK UNDO %d %d %d %d" % (
                count, 0, 0, depth,
            ), restored
        return "OK UNDO %d %d %d %d" % (
            count, restored.clock, len(restored.vehicles), depth,
        ), restored
