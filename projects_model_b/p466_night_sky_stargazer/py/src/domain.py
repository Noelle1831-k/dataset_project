"""Celestial entities, domain constants and field validation."""
from dataclasses import dataclass, replace
from lexer import ParseError, parse_id, parse_int, parse_name

KINDS = ("STAR", "PLANET", "GALAXY", "NEBULA")
MAG_MIN, MAG_MAX = 0, 3000
RA_MIN, RA_MAX = 0, 35999
DEC_MIN, DEC_MAX = -9000, 9000
FIELDS = ("kind", "magnitude", "ra", "dec", "constellation")


@dataclass(frozen=True)
class CelestialObject:
    """An immutable catalog record."""
    id: str
    kind: str
    magnitude: int
    ra: int
    dec: int
    constellation: str


def valid_kind(text):
    """Normalize one of the four supported object kinds."""
    kind = text.upper()
    if kind not in KINDS:
        raise ParseError("BAD_VALUE")
    return kind


def make_object(ident, kind, magnitude, ra, dec, constellation):
    """Build a validated object from raw command tokens."""
    ident = parse_id(ident)
    kind = valid_kind(kind)
    mag = parse_int(magnitude, MAG_MIN, MAG_MAX)
    right_ascension = parse_int(ra, RA_MIN, RA_MAX)
    declination = parse_int(dec, DEC_MIN, DEC_MAX)
    constellation = parse_name(constellation, allow_dash=True, max_len=20)
    return CelestialObject(ident, kind, mag, right_ascension, declination, constellation)


def decode_field(key, raw):
    """Decode one update assignment into a validated field value."""
    if key == "kind":
        return valid_kind(raw)
    if key == "magnitude":
        return parse_int(raw, MAG_MIN, MAG_MAX)
    if key == "ra":
        return parse_int(raw, RA_MIN, RA_MAX)
    if key == "dec":
        return parse_int(raw, DEC_MIN, DEC_MAX)
    if key == "constellation":
        return parse_name(raw, allow_dash=True, max_len=20)
    raise ParseError("BAD_FIELD")


def apply_fields(obj, changes):
    """Return a new object after validating every requested field."""
    if not changes:
        raise ParseError("SYNTAX")
    normalized = {}
    for key, raw in changes:
        if key not in FIELDS:
            raise ParseError("BAD_FIELD")
        normalized[key] = decode_field(key, raw)
    return replace(obj, **normalized)
