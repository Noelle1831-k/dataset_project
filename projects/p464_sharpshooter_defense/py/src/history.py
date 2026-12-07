"""Bounded undo stack holding full engine snapshots."""

from parser import MAX_HISTORY


class History:
    def __init__(self):
        self.frames = []

    def clear(self):
        self.frames = []

    def depth(self):
        return len(self.frames)

    def push(self, state):
        """Record a snapshot unless the depth cap is already reached."""
        if len(self.frames) >= MAX_HISTORY:
            self.frames.pop(0)
        self.frames.append(state.clone())
        return True

    def pop(self):
        """Return the most recent snapshot, or None when empty."""
        if len(self.frames) == 0:
            return None
        return self.frames.pop()

    def rollback(self, state):
        """Replay the latest inverse frame into the live state."""
        frame = self.pop()
        if frame is None:
            return None
        state.inited = frame.inited
        state.w = frame.w
        state.h = frame.h
        state.base_hp = frame.base_hp
        state.base_max = frame.base_max
        state.credits = frame.credits
        state.tick = frame.tick
        state.spawn_index = frame.spawn_index
        state.next_enemy = frame.next_enemy
        state.units = frame.units
        state.enemies = frame.enemies
        state.shots = frame.shots
        state.hits = frame.hits
        state.kills = frame.kills
        state.leaks = frame.leaks
        return state
