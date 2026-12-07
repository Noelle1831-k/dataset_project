"""Domain entities and invariants for the sports organization."""

from lexer import InputError, parse_int, parse_word, require_role, require_sport

ACTIVE = "ACTIVE"
MAX_RATING = 99
MAX_SALARY = 50000


class Athlete:
    """A mutable roster member with a stable identity and training history."""

    __slots__ = ("ident", "sport", "role", "rating", "salary", "sessions")

    def __init__(self, ident, sport, role, rating, salary, sessions=0):
        self.ident = ident
        self.sport = sport
        self.role = role
        self.rating = rating
        self.salary = salary
        self.sessions = sessions

    def train(self, delta):
        """Apply bounded rating growth and count one training session."""
        self.rating = min(MAX_RATING, self.rating + delta)
        self.sessions += 1
        return self.rating

    def as_tuple(self):
        """Expose an immutable snapshot representation for the journal."""
        return (self.ident, self.sport, self.role, self.rating, self.salary, self.sessions)


def build_athlete(tokens):
    """Validate SIGN fields and construct a domain athlete."""
    if len(tokens) != 5:
        raise InputError("BAD_SYNTAX")
    ident = parse_word(tokens[0], 1, 12)
    sport = require_sport(tokens[1])
    role = require_role(tokens[2])
    rating = parse_int(tokens[3], 1, MAX_RATING)
    salary = parse_int(tokens[4], 0, MAX_SALARY)
    return Athlete(ident, sport, role, rating, salary)


def restore_athlete(values):
    """Rehydrate an athlete from a journal tuple without revalidation."""
    return Athlete(*values)


def rating_band(rating):
    """Map a rating to a stable descriptive band used by reports."""
    if rating >= 85:
        return "elite"
    if rating >= 70:
        return "strong"
    if rating >= 50:
        return "solid"
    return "developing"
