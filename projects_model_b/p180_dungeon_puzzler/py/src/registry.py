"""Indexed room repository plus player scalar state and snapshot support."""

from domain import (
    DEFAULT_FOCUS,
    DEFAULT_MAXHP,
    ROOM_LIMIT,
    STATE_LOCKED,
    STATE_OPEN,
    STATE_SOLVED,
)


class Repository:
    """Player state and an id-indexed room table."""

    def __init__(self):
        self.rooms = {}
        self.initialized = False
        self.maxhp = DEFAULT_MAXHP
        self.focus_cap = DEFAULT_FOCUS
        self.hp = DEFAULT_MAXHP
        self.focus = DEFAULT_FOCUS
        self.score = 0
        self.turns = 0

    def reset(self, maxhp, focus):
        """Start a fresh run and drop every registered room."""
        self.rooms = {}
        self.initialized = True
        self.maxhp = maxhp
        self.focus_cap = focus
        self.hp = maxhp
        self.focus = focus
        self.score = 0
        self.turns = 0

    def is_full(self):
        """True when the fixed room table has no free slot."""
        return len(self.rooms) >= ROOM_LIMIT

    def add(self, room):
        """Insert a distinct room; caller already rejected duplicates."""
        if room.id in self.rooms:
            return False
        self.rooms[room.id] = room
        return True

    def get(self, rid):
        """Lookup by room id, or None when unknown."""
        return self.rooms.get(rid)

    def ordered(self):
        """Rooms in ascending id byte order for stable listings."""
        return [self.rooms[k] for k in sorted(self.rooms.keys())]

    def counts(self):
        """Return (solved, open, locked) tallies over registered rooms."""
        solved = 0
        open_rooms = 0
        locked = 0
        for room in self.rooms.values():
            if room.state == STATE_SOLVED:
                solved += 1
            elif room.state == STATE_OPEN:
                open_rooms += 1
            elif room.state == STATE_LOCKED:
                locked += 1
        return solved, open_rooms, locked

    def snapshot(self):
        """Deep-copy the mutable game state for journal replay."""
        rooms = {rid: room.copy() for rid, room in self.rooms.items()}
        return {
            "maxhp": self.maxhp,
            "focus_cap": self.focus_cap,
            "hp": self.hp,
            "focus": self.focus,
            "score": self.score,
            "turns": self.turns,
            "rooms": rooms,
        }

    def restore(self, snap):
        """Install a previously captured snapshot as current state."""
        self.maxhp = snap["maxhp"]
        self.focus_cap = snap["focus_cap"]
        self.hp = snap["hp"]
        self.focus = snap["focus"]
        self.score = snap["score"]
        self.turns = snap["turns"]
        self.rooms = {rid: room.copy() for rid, room in snap["rooms"].items()}
        self.initialized = True
