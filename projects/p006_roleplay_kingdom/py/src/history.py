"""Undo journal: full state capture, bounded stack and inverse restoration."""

from store import Structure

HISTORY_LIMIT = 512


def capture(state):
    """Freeze the whole kingdom into one immutable tuple frame."""
    rows = []
    for sid in state.ordered_ids():
        structure = state.get(sid)
        rows.append((structure.sid, structure.kind, structure.gold_cost,
                     structure.wood_cost, structure.stone_cost,
                     structure.income, structure.build_turn))
    return (state.gold, state.food, state.wood, state.stone, state.turn,
            state.army, state.wins, state.territories, rows)


def restore(state, frame):
    """Rebuild the live state in place from a previously captured frame."""
    state.gold = frame[0]
    state.food = frame[1]
    state.wood = frame[2]
    state.stone = frame[3]
    state.turn = frame[4]
    state.army = frame[5]
    state.wins = frame[6]
    state.territories = frame[7]
    state.structures = {}
    for row in frame[8]:
        structure = Structure(row[0], row[1], row[2], row[3], row[4], row[5], row[6])
        state.insert(structure)


class History:
    """Bounded stack of snapshots; the oldest frame is evicted first."""

    def __init__(self):
        self.frames = []

    def clear(self):
        """Drop every recorded frame."""
        self.frames = []

    def depth(self):
        """Number of restorable frames currently held."""
        return len(self.frames)

    def push(self, state):
        """Record the pre-mutation state, evicting the oldest when full."""
        self.frames.append(capture(state))
        if len(self.frames) > HISTORY_LIMIT:
            del self.frames[0]

    def undo(self, state):
        """Pop the newest frame and replay it; False when nothing to undo."""
        if not self.frames:
            return False
        frame = self.frames.pop()
        restore(state, frame)
        return True
