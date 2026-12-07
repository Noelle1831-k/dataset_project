"""Card entity and the in-memory library container."""

MAX_CARDS = 3000


class Card:
    """One concise study summary."""

    __slots__ = ("cid", "category", "difficulty", "minutes", "score", "title")

    def __init__(self, cid, category, difficulty, minutes, score, title):
        self.cid = cid
        self.category = category
        self.difficulty = difficulty
        self.minutes = minutes
        self.score = score
        self.title = title

    def copy(self):
        return Card(self.cid, self.category, self.difficulty,
                    self.minutes, self.score, self.title)

    def density(self):
        """Integer value density: quality points per thousand minutes."""
        if self.minutes <= 0:
            return 0
        return self.score * 1000 // self.minutes


class Store:
    """Insertion-ordered card container with linear id lookup."""

    def __init__(self):
        self.cards = []

    def count(self):
        return len(self.cards)

    def at(self, index):
        if index < 0 or index >= len(self.cards):
            return None
        return self.cards[index]

    def index_of(self, cid):
        i = 0
        while i < len(self.cards):
            if self.cards[i].cid == cid:
                return i
            i += 1
        return -1

    def find(self, cid):
        idx = self.index_of(cid)
        if idx < 0:
            return None
        return self.cards[idx]

    def insert(self, card):
        if len(self.cards) >= MAX_CARDS:
            return False
        self.cards.append(card)
        return True

    def remove(self, cid):
        idx = self.index_of(cid)
        if idx < 0:
            return None
        return self.cards.pop(idx)

    def clone(self):
        return [card.copy() for card in self.cards]

    def restore(self, snapshot):
        self.cards = [card.copy() for card in snapshot]

    def categories(self):
        seen = {}
        for card in self.cards:
            seen[card.category] = True
        return sorted(seen)

    def total_minutes(self):
        total = 0
        for card in self.cards:
            total += card.minutes
        return total
