"""LIFO action records and undo storage for the notebook."""

MAX_HISTORY = 4000


class Action:
    def __init__(self, kind, note_id=0, title="", tag="", score=0, a=0, b=0, neighbors=None):
        self.kind = kind
        self.id = note_id
        self.title = title
        self.tag = tag
        self.score = score
        self.a = a
        self.b = b
        self.neighbors = [] if neighbors is None else list(neighbors)


class History:
    def __init__(self):
        self.items = []

    def push(self, action):
        if len(self.items) >= MAX_HISTORY:
            self.items.pop(0)
        self.items.append(action)

    def pop(self):
        if not self.items:
            return None
        return self.items.pop()

    def empty(self):
        return len(self.items) == 0
