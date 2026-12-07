"""Snapshot journal backing deterministic palette rollback."""
from domain import copy_colors


class JournalLog:
    """Maintains one immutable-state history chain per palette."""

    def __init__(self):
        self._chains = {}

    def attach(self, pid):
        """Start a palette history at its empty creation state."""
        self._chains[pid] = [[]]

    def record(self, pid, colors):
        """Append a post-mutation snapshot to the palette chain."""
        self._chains[pid].append(copy_colors(colors))

    def depth(self, pid):
        """Count undoable mutations for a palette."""
        return len(self._chains.get(pid, [])) - 1

    def rollback(self, pid, steps):
        """Restore the state before the newest N mutations."""
        chain = self._chains.get(pid)
        if chain is None or steps < 1 or steps >= len(chain):
            return None
        target = len(chain) - steps - 1
        state = copy_colors(chain[target])
        del chain[target + 1:]
        return state

    def snapshot_count(self, pid):
        """Expose total snapshots, including the creation baseline."""
        return len(self._chains.get(pid, []))

    def discard(self, pid):
        """Remove a history chain after repository deletion."""
        self._chains.pop(pid, None)
