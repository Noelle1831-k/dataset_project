"""Catalog entity model, domain constants, and invariant validation."""

from dataclasses import dataclass, replace
import re

from lexer import CliError, parse_int, require

KINDS = ("star", "planet", "moon", "dwarf", "comet")
MUTABLE_FIELDS = ("name", "kind", "parent", "orbit_km", "radius_km", "period_days")
ID_RE = re.compile(r"^[a-z][a-z0-9_]{0,23}$")
NAME_RE = re.compile(r"^[A-Za-z0-9_.-]{1,24}$")
ROOT = "-"


@dataclass
class Entity:
    """One celestial body held by the repository."""

    ident: str
    name: str
    kind: str
    parent: str
    orbit_km: int
    radius_km: int
    period_days: int
    seq: int


def copy_entity(entity):
    """Return an independent snapshot suitable for the undo journal."""
    return replace(entity)


def make_entity(args, seq):
    """Build and validate an entity from REGISTER arguments."""
    ident = require(args, "id")
    if not ID_RE.match(ident):
        raise CliError("ERR ARG")
    name = require(args, "name")
    if not NAME_RE.match(name):
        raise CliError("ERR ARG")
    kind = require(args, "kind")
    if kind not in KINDS:
        raise CliError("ERR ARG")
    parent = require(args, "parent")
    if parent != ROOT and not ID_RE.match(parent):
        raise CliError("ERR ARG")
    orbit_km = parse_int(require(args, "orbit_km"), 0, 10_000_000_000)
    radius_km = parse_int(require(args, "radius_km"), 1, 10_000_000)
    period_days = parse_int(require(args, "period_days"), 0, 1_000_000)
    entity = Entity(ident, name, kind, parent, orbit_km, radius_km, period_days, seq)
    check_invariants(entity)
    return entity


def check_invariants(entity):
    """Validate constant-width and cross-field rules on one entity."""
    if not ID_RE.match(entity.ident) or not NAME_RE.match(entity.name):
        raise CliError("ERR ARG")
    if entity.kind not in KINDS:
        raise CliError("ERR ARG")
    if entity.kind == "star" and entity.parent != ROOT:
        raise CliError("ERR CONSTRAINT")
    if entity.kind != "star" and entity.parent == ROOT:
        raise CliError("ERR CONSTRAINT")
    if entity.radius_km < 1 or entity.orbit_km < 0 or entity.period_days < 0:
        raise CliError("ERR ARG")


def apply_field(entity, field, text):
    """Apply one validated UPDATE field, preserving the entity identity."""
    if field not in MUTABLE_FIELDS:
        raise CliError("ERR ARG")
    if field == "name":
        if not NAME_RE.match(text):
            raise CliError("ERR ARG")
        entity.name = text
    elif field == "kind":
        if text not in KINDS:
            raise CliError("ERR ARG")
        entity.kind = text
    elif field == "parent":
        if text != ROOT and not ID_RE.match(text):
            raise CliError("ERR ARG")
        entity.parent = text
    elif field == "orbit_km":
        entity.orbit_km = parse_int(text, 0, 10_000_000_000)
    elif field == "radius_km":
        entity.radius_km = parse_int(text, 1, 10_000_000)
    else:
        entity.period_days = parse_int(text, 0, 1_000_000)
    check_invariants(entity)


def metric_value(entity, metric):
    """Resolve a leaderboard metric name to its integer value."""
    if metric == "radius":
        return entity.radius_km
    if metric == "orbit":
        return entity.orbit_km
    if metric == "period":
        return entity.period_days
    raise CliError("ERR ARG")
