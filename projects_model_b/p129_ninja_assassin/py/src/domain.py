"""Mission target entity, status constants and invariant checks."""
from dataclasses import dataclass, replace

from lexer import LexError

ACTIVE = "ACTIVE"
NEUTRALIZED = "NEUTRALIZED"
EVADED = "EVADED"
STATUSES = {ACTIVE, NEUTRALIZED, EVADED}
THREAT_MAX = 1000
STEALTH_MAX = 1000
BOUNTY_MAX = 999999


@dataclass
class Target:
    """A single mission contract with integer-only attributes."""

    id: str
    zone: str
    threat: int
    stealth: int
    bounty: int
    status: str = ACTIVE


def make_target(ident, zone, threat, stealth, bounty, status=ACTIVE):
    """Build an entity after validating every domain invariant."""
    target = Target(ident, zone, threat, stealth, bounty, status.upper())
    check_invariants(target)
    return target


def check_invariants(target):
    """Raise RANGE/ARG when a target leaves the declared domain envelope."""
    if not 0 <= target.threat <= THREAT_MAX:
        raise LexError("RANGE")
    if not 0 <= target.stealth <= STEALTH_MAX:
        raise LexError("RANGE")
    if not 1 <= target.bounty <= BOUNTY_MAX:
        raise LexError("RANGE")
    if target.status not in STATUSES:
        raise LexError("ARG")


def clone_target(target):
    """Return a detached copy suitable for a journal snapshot."""
    return replace(target)


def apply_patch(target, threat_delta=0, stealth_delta=0, bounty_delta=0, status=None):
    """Create a patched copy; the caller commits only if this succeeds."""
    patch = {
        "threat": target.threat + threat_delta,
        "stealth": target.stealth + stealth_delta,
        "bounty": target.bounty + bounty_delta,
    }
    result = replace(target, **patch)
    if status is not None:
        result.status = status
    check_invariants(result)
    return result


def canonical(target):
    """Render the stable TARGET line shared by filter and inspect output."""
    return (f"TARGET id={target.id} zone={target.zone} threat={target.threat} "
            f"stealth={target.stealth} bounty={target.bounty} status={target.status}")
