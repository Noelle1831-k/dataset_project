"""In-memory leg table with id lookup, ordered scanning and undo journal."""

HISTORY_LIMIT = 100


class Store:
    """Holds every travel leg plus the bounded mutation journal."""

    def __init__(self):
        self.legs = {}
        self.history = []

    def count(self):
        return len(self.legs)

    def has(self, leg_id):
        return leg_id in self.legs

    def get(self, leg_id):
        return self.legs.get(leg_id)

    def put(self, leg):
        self.legs[leg["id"]] = leg

    def drop(self, leg_id):
        if leg_id in self.legs:
            del self.legs[leg_id]

    def ids(self):
        return sorted(self.legs.keys())

    def all_sorted(self):
        """Every leg in ascending id order, the canonical scan order."""
        ordered = []
        for leg_id in self.ids():
            ordered.append(self.legs[leg_id])
        return ordered

    @staticmethod
    def clone(leg):
        if leg is None:
            return None
        return dict(leg)
