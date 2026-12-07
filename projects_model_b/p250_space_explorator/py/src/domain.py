"""Celestial body entity definition, invariants and derived tier rules."""

from lexer import KINDS, decode_id, decode_int, decode_kind, decode_name

ORBIT_MIN = 0
ORBIT_MAX = 100000
MASS_MIN = 1
MASS_MAX = 1000000
HAZARD_MIN = 0
HAZARD_MAX = 100

TIER_A = 75
TIER_B = 40
TIER_C = 15

MUTABLE_FIELDS = ("name", "kind", "orbit", "mass", "hazard")


class Body:
    """Immutable-ish record describing one catalogued celestial body."""

    __slots__ = ("body_id", "name", "kind", "orbit", "mass", "hazard")

    def __init__(self, body_id, name, kind, orbit, mass, hazard):
        self.body_id = body_id
        self.name = name
        self.kind = kind
        self.orbit = orbit
        self.mass = mass
        self.hazard = hazard

    def tier(self):
        """Return the hazard tier letter for this body."""
        if self.hazard >= TIER_A:
            return "A"
        if self.hazard >= TIER_B:
            return "B"
        if self.hazard >= TIER_C:
            return "C"
        return "D"

    def score(self):
        """Return the deterministic composite ranking score."""
        mass_part = self.mass // 1000
        orbit_part = self.orbit // 100
        if orbit_part > 1000:
            orbit_part = 1000
        return self.hazard * 100 + mass_part + orbit_part

    def row(self):
        """Render the compact FILTER row for this body."""
        return "ROW %s %s %d %d %d" % (
            self.body_id, self.kind, self.orbit, self.mass, self.hazard
        )

    def line(self):
        """Render the PROBE body line for this body."""
        return "BODY %s %s %d %d %d %s" % (
            self.body_id, self.kind, self.orbit, self.mass, self.hazard, self.tier()
        )

    def copy_with(self, field, value):
        """Return a new Body with a single field replaced."""
        return Body(
            self.body_id,
            value if field == "name" else self.name,
            value if field == "kind" else self.kind,
            value if field == "orbit" else self.orbit,
            value if field == "mass" else self.mass,
            value if field == "hazard" else self.hazard,
        )


def build_body(tokens):
    """Build a validated Body from six REGISTER argument tokens."""
    if len(tokens) != 6:
        raise ValueError("ERR SYNTAX")
    body_id = decode_id(tokens[0])
    name = decode_name(tokens[1])
    kind = decode_kind(tokens[2])
    orbit = decode_int(tokens[3], ORBIT_MIN, ORBIT_MAX)
    mass = decode_int(tokens[4], MASS_MIN, MASS_MAX)
    hazard = decode_int(tokens[5], HAZARD_MIN, HAZARD_MAX)
    return Body(body_id, name, kind, orbit, mass, hazard)


def decode_field(field):
    """Validate a mutable field name."""
    if field not in MUTABLE_FIELDS:
        raise ValueError("ERR BAD_FIELD")
    return field


def decode_field_value(field, raw):
    """Decode a replacement value for the named mutable field."""
    if field == "name":
        return decode_name(raw)
    if field == "kind":
        return decode_kind(raw)
    if field == "orbit":
        return decode_int(raw, ORBIT_MIN, ORBIT_MAX)
    if field == "mass":
        return decode_int(raw, MASS_MIN, MASS_MAX)
    return decode_int(raw, HAZARD_MIN, HAZARD_MAX)


def kind_index(kind):
    """Return the stable ordering index for a kind token."""
    return KINDS.index(kind)
