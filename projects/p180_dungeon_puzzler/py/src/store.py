"""Entity containers, puzzle index and full-state snapshots."""


class Puzzle:
    """One puzzle placed inside a dungeon room."""

    def __init__(self, pid, room, kind, difficulty, reward):
        self.pid = pid
        self.room = room
        self.kind = kind
        self.difficulty = difficulty
        self.reward = reward
        self.hints = 0
        self.solved = 0


class Store:
    """Dungeon state plus an id keyed puzzle index."""

    def __init__(self):
        self.rooms = 0
        self.gold = 0
        self.score = 0
        self.moves = 0
        self.room = 1
        self.seq = 0
        self.ready = False
        self.puzzles = []
        self.index = {}

    def reset(self, rooms, gold):
        """Initialize a fresh dungeon and drop all puzzles."""
        self.rooms = rooms
        self.gold = gold
        self.score = 0
        self.moves = 0
        self.room = 1
        self.seq = 0
        self.ready = True
        self.puzzles = []
        self.index = {}

    def add(self, room, kind, difficulty, reward):
        """Append a puzzle and return its freshly assigned identifier."""
        self.seq += 1
        puzzle = Puzzle(self.seq, room, kind, difficulty, reward)
        self.puzzles.append(puzzle)
        self.index[puzzle.pid] = puzzle
        return puzzle.pid

    def find(self, pid):
        """Look up a puzzle by identifier, or None."""
        if pid in self.index:
            return self.index[pid]
        return None

    def unsolved(self):
        """Return the unsolved puzzles in insertion order."""
        out = []
        for puzzle in self.puzzles:
            if puzzle.solved == 0:
                out.append(puzzle)
        return out

    def snapshot(self):
        """Capture a deep immutable copy of the whole dungeon state."""
        rows = []
        for puzzle in self.puzzles:
            rows.append((puzzle.pid, puzzle.room, puzzle.kind, puzzle.difficulty,
                         puzzle.reward, puzzle.hints, puzzle.solved))
        return (self.rooms, self.gold, self.score, self.moves, self.room,
                self.seq, self.ready, tuple(rows))

    def restore(self, snap):
        """Rebuild the store from a snapshot produced by snapshot()."""
        self.rooms, self.gold, self.score = snap[0], snap[1], snap[2]
        self.moves, self.room, self.seq = snap[3], snap[4], snap[5]
        self.ready = snap[6]
        self.puzzles = []
        self.index = {}
        for row in snap[7]:
            puzzle = Puzzle(row[0], row[1], row[2], row[3], row[4])
            puzzle.hints = row[5]
            puzzle.solved = row[6]
            self.puzzles.append(puzzle)
            self.index[puzzle.pid] = puzzle
