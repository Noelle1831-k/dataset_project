"""Domain entities, invariants, and congestion policy for the traffic sim."""

from dataclasses import dataclass

KINDS = ("road", "signal", "transit")
ZONES = ("north", "south", "east", "west")
LEVELS = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
MODES = ("balanced", "priority")


class DomainError(Exception):
    """A policy violation carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Asset:
    """A managed piece of traffic infrastructure."""

    ident: str
    kind: str
    zone: str
    flow: int
    capacity: int


def is_member(value, choices):
    """Return true when value is one of the declared constants."""
    return value in choices


def congestion_level(util):
    """Classify exact basis-point utilization into a congestion band."""
    if util <= 6000:
        return "LOW"
    if util <= 8500:
        return "MEDIUM"
    if util <= 10000:
        return "HIGH"
    return "CRITICAL"


def utilization(asset):
    """Compute non-negative basis points with integer floor semantics."""
    return (asset.flow * 10000) // asset.capacity


def alert_cutoff(mode):
    """Return the mode-specific utilization threshold for alert reporting."""
    return 8500 if mode == "balanced" else 7000


def build_asset(ident, kind, zone, flow, capacity):
    """Build a validated asset or raise a domain error."""
    if not is_member(kind, KINDS) or not is_member(zone, ZONES):
        raise DomainError("ARG")
    if flow < 0 or flow > 1000000 or capacity < 1 or capacity > 1000000:
        raise DomainError("ARG")
    return Asset(ident, kind, zone, flow, capacity)


def revise_asset(asset, flow=None, capacity=None, zone=None):
    """Apply optional field revisions after validating their bounds."""
    if flow is not None and (flow < 0 or flow > 1000000):
        raise DomainError("ARG")
    if capacity is not None and (capacity < 1 or capacity > 1000000):
        raise DomainError("ARG")
    if zone is not None and not is_member(zone, ZONES):
        raise DomainError("ARG")
    if flow is not None:
        asset.flow = flow
    if capacity is not None:
        asset.capacity = capacity
    if zone is not None:
        asset.zone = zone
    return asset
