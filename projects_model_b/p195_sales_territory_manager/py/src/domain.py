"""Domain entities, invariants and canonical formatting."""

from dataclasses import dataclass, replace

from lexer import valid_ident, valid_name, normalize_region


@dataclass
class Representative:
    """A sales representative with a regional quota."""

    rep_id: str
    name: str
    region: str
    quota: int


@dataclass
class Territory:
    """A territory assigned to one representative."""

    territory_id: str
    rep_id: str
    region: str
    potential: int
    target: int
    actual: int
    status: str

    def copy(self):
        """Return an independent snapshot suitable for journal replay."""
        return replace(self)


def make_representative(rep_id, name, region, quota):
    """Validate inputs and construct a representative."""
    region_code = normalize_region(region)
    if not valid_ident(rep_id) or not valid_name(name) or region_code is None:
        raise ValueError("invalid representative field")
    if quota < 0 or quota > 100_000_000:
        raise ValueError("quota out of range")
    return Representative(rep_id, name, region_code, quota)


def make_territory(territory_id, rep_id, region, potential, target, actual=0):
    """Validate territory invariants and construct an entity."""
    region_code = normalize_region(region)
    if not valid_ident(territory_id) or not valid_ident(rep_id):
        raise ValueError("invalid identifier")
    if region_code is None or potential < 0 or target < 1 or actual < 0:
        raise ValueError("invalid territory value")
    if potential > 100_000_000 or target > 100_000_000:
        raise ValueError("territory value out of range")
    if actual > 100_000_000:
        raise ValueError("actual out of range")
    return Territory(territory_id, rep_id, region_code, potential, target, actual, "active")


def territory_score(territory):
    """Compute attainment in basis points using non-negative floor division."""
    return territory.actual * 10000 // territory.target


def canonical_territory(territory):
    """Render the shared territory value line without a trailing newline."""
    return " ".join((
        territory.territory_id,
        territory.rep_id,
        territory.region,
        str(territory.potential),
        str(territory.target),
        str(territory.actual),
        territory.status,
        str(territory_score(territory)),
    ))
