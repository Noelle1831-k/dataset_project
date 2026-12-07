"""Festival state container, slot table and snapshot support."""

SLOT_COUNT = 12
MAX_DRAW = 5000
MIN_FEE = 1


class Booking:
    def __init__(self, ident, genre, fee, draw, slot):
        self.id = ident
        self.genre = genre
        self.fee = fee
        self.draw = draw
        self.slot = slot

    def value(self):
        return (self.draw * 1000) // self.fee

    def as_tuple(self):
        return (self.id, self.genre, self.fee, self.draw, self.slot)


class Festival:
    def __init__(self):
        self.reset(0)

    def reset(self, budget):
        self.initialized = True
        self.budget = budget
        self.price_cents = 6000
        self.reputation = 50
        self.day = 0
        self.tickets = 0
        self.revenue_cents = 0
        self.spent = 0
        self.bookings = []

    def find(self, ident):
        for booking in self.bookings:
            if booking.id == ident:
                return booking
        return None

    def slot_owner(self, slot):
        for booking in self.bookings:
            if booking.slot == slot:
                return booking
        return None

    def count(self):
        return len(self.bookings)

    def draw_sum(self):
        total = 0
        for booking in self.bookings:
            total += booking.draw
        return total

    def genre_summary(self):
        counts = {}
        for booking in self.bookings:
            counts[booking.genre] = counts.get(booking.genre, 0) + 1
        return counts

    def sorted_by_slot(self, genre=None):
        rows = self.bookings
        if genre is not None:
            rows = [item for item in rows if item.genre == genre]
        return sorted(rows, key=lambda item: item.slot)

    def snapshot(self):
        return {
            "day": self.day,
            "budget": self.budget,
            "price_cents": self.price_cents,
            "reputation": self.reputation,
            "tickets": self.tickets,
            "revenue_cents": self.revenue_cents,
            "spent": self.spent,
            "bookings": [booking.as_tuple() for booking in self.bookings],
        }

    def restore(self, snap):
        self.day = snap["day"]
        self.budget = snap["budget"]
        self.price_cents = snap["price_cents"]
        self.reputation = snap["reputation"]
        self.tickets = snap["tickets"]
        self.revenue_cents = snap["revenue_cents"]
        self.spent = snap["spent"]
        self.bookings = [Booking(*row) for row in snap["bookings"]]
