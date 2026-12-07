"""Core note container, style presets and positional indexing."""

MAX_EVENTS = 256

STYLES = [
    ("RAW", 60, 0xFFF),
    ("POP", 120, (1 << 0) | (1 << 2) | (1 << 4) | (1 << 5) | (1 << 7) | (1 << 9) | (1 << 11)),
    ("JAZZ", 96, (1 << 0) | (1 << 3) | (1 << 5) | (1 << 6) | (1 << 7) | (1 << 10)),
    ("FOLK", 100, (1 << 0) | (1 << 2) | (1 << 4) | (1 << 7) | (1 << 9)),
    ("CLASSICAL", 88, (1 << 0) | (1 << 2) | (1 << 3) | (1 << 5) | (1 << 7) | (1 << 8) | (1 << 11)),
]


class Note:
    """A single melody event; `id` is unique inside the store."""

    def __init__(self, sid, pitch, dur, vel):
        self.id = sid
        self.pitch = pitch
        self.dur = dur
        self.vel = vel

    def clone(self):
        return Note(self.id, self.pitch, self.dur, self.vel)


class Store:
    """Ordered event list plus the currently loaded style preset."""

    def __init__(self):
        self.events = []
        self.style_idx = 0

    def style_name(self):
        return STYLES[self.style_idx][0]

    def tempo(self):
        return STYLES[self.style_idx][1]

    def mask(self):
        return STYLES[self.style_idx][2]

    def count(self):
        return len(self.events)

    def find(self, sid):
        for idx, ev in enumerate(self.events):
            if ev.id == sid:
                return idx
        return -1

    def get(self, sid):
        idx = self.find(sid)
        if idx < 0:
            return None
        return self.events[idx]

    def append(self, ev):
        if len(self.events) >= MAX_EVENTS:
            return -1
        self.events.append(ev)
        return len(self.events) - 1

    def insert_at(self, pos, ev):
        if len(self.events) >= MAX_EVENTS:
            return -1
        if pos < 0:
            pos = 0
        if pos > len(self.events):
            pos = len(self.events)
        self.events.insert(pos, ev)
        return pos

    def remove_at(self, pos):
        if pos < 0 or pos >= len(self.events):
            return None
        return self.events.pop(pos)


def style_index(name):
    for idx, entry in enumerate(STYLES):
        if entry[0] == name:
            return idx
    return -1
