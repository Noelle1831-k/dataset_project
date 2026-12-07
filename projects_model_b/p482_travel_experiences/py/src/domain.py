"""Domain entities, catalog constants and invariant checks for travel experiences."""

from dataclasses import dataclass

from lexer import (ID_ALPHABET, WORD_ALPHABET, LexError, parse_choice,
                   parse_range, parse_word)

THEMES = ("adventure", "culture", "cuisine", "nature", "wellness")
STATUS_ACTIVE = "active"
STATUS_PAUSED = "paused"
STATUSES = (STATUS_ACTIVE, STATUS_PAUSED)
BP = 10000
DURATION_MAX = 100000
COST_MAX = 10000000
SLOTS_MAX = 10000
GUESTS_MAX = 20
REGISTER_FIELDS = ("id", "name", "theme", "duration", "cost", "region", "slots")
UPDATE_FIELDS = ("cost", "slots", "status", "duration")


@dataclass
class Experience:
    """A catalog entry plus its booking and review accumulators."""

    ident: str
    name: str
    theme: str
    duration: int
    cost: int
    region: str
    slots: int
    status: str = STATUS_ACTIVE
    rating_sum: int = 0
    rating_count: int = 0
    revenue: int = 0
    bookings: int = 0

    def rating_bp(self):
        """Average review score in basis points, floored when not exact."""
        if self.rating_count == 0:
            return 0
        return (self.rating_sum * BP) // self.rating_count

    def is_active(self):
        """Report whether the listing currently accepts bookings."""
        return self.status == STATUS_ACTIVE

    def apply_booking(self, guests):
        """Consume slots, accumulate revenue and return the integer total."""
        total = self.cost * guests
        self.slots -= guests
        self.revenue += total
        self.bookings += 1
        return total

    def add_review(self, rating):
        """Fold one 1..5 rating into the accumulators and return the new average."""
        self.rating_sum += rating
        self.rating_count += 1
        return self.rating_bp()

    def snapshot(self):
        """Capture every mutable field for later journal replay."""
        return (self.ident, self.name, self.theme, self.duration, self.cost,
                self.region, self.slots, self.status, self.rating_sum,
                self.rating_count, self.revenue, self.bookings)


def build_experience(values):
    """Validate a REGISTER field map and construct a fresh experience."""
    for key in values:
        if key not in REGISTER_FIELDS:
            raise LexError("EXTRA_ARG")
    for key in REGISTER_FIELDS:
        if key not in values:
            raise LexError("BAD_FIELD")
    ident = parse_word(values["id"], 1, 32, ID_ALPHABET, "BAD_ID")
    name = parse_word(values["name"], 1, 40, WORD_ALPHABET, "BAD_FIELD")
    region = parse_word(values["region"], 1, 24, WORD_ALPHABET, "BAD_FIELD")
    theme = parse_choice(values["theme"], THEMES, "BAD_THEME")
    duration = parse_range(values["duration"], 1, DURATION_MAX)
    cost = parse_range(values["cost"], 0, COST_MAX)
    slots = parse_range(values["slots"], 0, SLOTS_MAX)
    return Experience(ident, name, theme, duration, cost, region, slots)


def validate_update(key, raw):
    """Type-check one UPDATE assignment and return its canonical value."""
    if key == "cost":
        return parse_range(raw, 0, COST_MAX)
    if key == "slots":
        return parse_range(raw, 0, SLOTS_MAX)
    if key == "duration":
        return parse_range(raw, 1, DURATION_MAX)
    if key == "status":
        return parse_choice(raw, STATUSES, "BAD_STATUS")
    raise LexError("BAD_FIELD")
