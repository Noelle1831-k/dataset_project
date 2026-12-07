"""Domain entities, field policy, and invariant checks."""

from lexer import SPORTS, FIELDS, is_name, is_sport, parse_int

ACTIVE = "ACTIVE"


class Athlete:
    """One registered athlete and their coordination counters."""

    def __init__(self, aid, name, sport, skill, avail):
        self.id = aid
        self.name = name
        self.sport = sport
        self.skill = skill
        self.avail = avail
        self.matches = 0
        self.status = ACTIVE

    def copy(self):
        """Return a detached snapshot copy."""
        other = Athlete(self.id, self.name, self.sport, self.skill, self.avail)
        other.matches = self.matches
        other.status = self.status
        return other

    def line(self):
        """Canonical athlete representation, excluding internal status."""
        return "ATHLETE %d %s %s %d %d %d" % (
            self.id, self.name, self.sport, self.skill, self.avail, self.matches
        )


def decode_athlete(tokens):
    """Build a validated athlete from REGISTER operands."""
    if len(tokens) != 5:
        return None, "SYNTAX"
    aid = parse_int(tokens[0], 1, 9999)
    skill = parse_int(tokens[3], 1, 10)
    avail = parse_int(tokens[4], 1, 40)
    if aid is None or skill is None or avail is None:
        return None, "ARG"
    if not is_name(tokens[1]) or not is_sport(tokens[2]):
        return None, "ARG"
    return Athlete(aid, tokens[1], tokens[2], skill, avail), None


def apply_field(athlete, field, raw):
    """Apply and validate a single UPDATE assignment in place."""
    if field == "name":
        if not is_name(raw):
            return "ARG"
        athlete.name = raw
    elif field == "sport":
        if not is_sport(raw):
            return "ARG"
        athlete.sport = raw
    elif field == "skill":
        value = parse_int(raw, 1, 10)
        if value is None:
            return "ARG"
        athlete.skill = value
    elif field == "avail":
        value = parse_int(raw, 1, 40)
        if value is None:
            return "ARG"
        athlete.avail = value
    else:
        return "FIELD"
    return None


def field_names():
    """Expose the canonical mutable field vocabulary."""
    return FIELDS


def sport_names():
    """Expose the canonical sport vocabulary."""
    return SPORTS


def can_match(left, right):
    """A pairing requires different ids, same sport, and active records."""
    return left.id != right.id and left.sport == right.sport and \
        left.status == ACTIVE and right.status == ACTIVE
