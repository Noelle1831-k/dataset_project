"""Celestial domain entities, kind constants and invariant checks."""
from dataclasses import dataclass

from lexer import LexError, decode_id, decode_int, decode_kind, decode_word, require

KIND_ORDER = ("STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER")
RA_MIN, RA_MAX = 0, 35999
DEC_MIN, DEC_MAX = -9000, 9000
MAG_MIN, MAG_MAX = -500, 600
VISIBLE_MAG = 60
PLANET_MAG_LO, PLANET_MAG_HI = -50, 120
OUTLIER_DELTA = 250
REGISTER_KEYS = ("id", "name", "kind", "ra", "dec", "mag")
UPDATE_FIELDS = ("name", "kind", "ra", "dec", "mag")


@dataclass
class Entity:
    """One catalogued celestial object in scaled integer coordinates."""

    oid: str
    name: str
    kind: str
    ra: int
    dec: int
    mag: int


def check_invariants(ent):
    """Enforce coordinate windows and the planet magnitude policy."""
    if ent.ra < RA_MIN or ent.ra > RA_MAX:
        raise LexError("RANGE")
    if ent.dec < DEC_MIN or ent.dec > DEC_MAX:
        raise LexError("RANGE")
    if ent.mag < MAG_MIN or ent.mag > MAG_MAX:
        raise LexError("RANGE")
    if ent.kind == "PLANET" and (ent.mag < PLANET_MAG_LO or ent.mag > PLANET_MAG_HI):
        raise LexError("POLICY")
    return ent


def build_entity(pairs):
    """Build a validated Entity from decoded key=value pairs."""
    require(pairs, REGISTER_KEYS)
    ent = Entity(
        oid=decode_id(pairs["id"]),
        name=decode_word(pairs["name"]),
        kind=decode_kind(pairs["kind"]),
        ra=decode_int(pairs["ra"], RA_MIN, RA_MAX),
        dec=decode_int(pairs["dec"], DEC_MIN, DEC_MAX),
        mag=decode_int(pairs["mag"], MAG_MIN, MAG_MAX),
    )
    return check_invariants(ent)


def decode_field(field, raw):
    """Decode a single UPDATE payload for the named field."""
    if field == "name":
        return decode_word(raw)
    if field == "kind":
        return decode_kind(raw)
    if field == "ra":
        return decode_int(raw, RA_MIN, RA_MAX)
    if field == "dec":
        return decode_int(raw, DEC_MIN, DEC_MAX)
    if field == "mag":
        return decode_int(raw, MAG_MIN, MAG_MAX)
    raise LexError("ARG")


def apply_field(ent, field, value):
    """Return a validated copy of ent with one field replaced."""
    clone = Entity(ent.oid, ent.name, ent.kind, ent.ra, ent.dec, ent.mag)
    if field == "name":
        clone.name = value
    elif field == "kind":
        clone.kind = value
    elif field == "ra":
        clone.ra = value
    elif field == "dec":
        clone.dec = value
    elif field == "mag":
        clone.mag = value
    else:
        raise LexError("ARG")
    return check_invariants(clone)


def is_visible(ent):
    """Naked-eye visibility test in scaled magnitudes."""
    return ent.mag <= VISIBLE_MAG


def render_row(ent):
    """Canonical ROW projection used by filter output."""
    return "ROW id=%s name=%s kind=%s ra=%d dec=%d mag=%d" % (
        ent.oid, ent.name, ent.kind, ent.ra, ent.dec, ent.mag)


def kind_blank_counts():
    """Return a zeroed counter map keyed by kind."""
    counts = {}
    for kind in KIND_ORDER:
        counts[kind] = 0
    return counts
