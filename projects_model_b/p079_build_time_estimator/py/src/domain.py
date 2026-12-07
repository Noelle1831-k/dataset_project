"""Build-project entities, status policy, and exact estimation formulas."""
from dataclasses import dataclass, replace

FAST_LIMIT = 60
NORMAL_LIMIT = 180
STATUSES = ("FAST", "NORMAL", "SLOW")


@dataclass(frozen=True)
class Project:
    """Immutable project parameters used for deterministic estimates."""

    ident: str
    modules: int
    loc: int
    complexity: int
    team: int


def ceil_div(numerator, denominator):
    """Return a non-negative ceiling quotient for positive inputs."""
    return (numerator + denominator - 1) // denominator


def estimate(project):
    """Compute build minutes split into compile, link, and coordination."""
    compile_minutes = ceil_div(project.loc * project.complexity, 1000)
    link_minutes = project.modules * 3
    coordination_minutes = ceil_div(project.modules * 8, project.team)
    total = 5 + compile_minutes + link_minutes + coordination_minutes
    return compile_minutes, link_minutes, coordination_minutes, total


def status_for(total):
    """Classify a total using inclusive FAST/NORMAL thresholds."""
    if total <= FAST_LIMIT:
        return "FAST"
    if total <= NORMAL_LIMIT:
        return "NORMAL"
    return "SLOW"


def build_project(ident, fields):
    """Build an entity from already-validated integer fields."""
    return Project(
        ident=ident,
        modules=fields["modules"],
        loc=fields["loc"],
        complexity=fields["complexity"],
        team=fields["team"],
    )


def apply_changes(project, fields):
    """Return a replaced entity after applying validated field changes."""
    return replace(project, **fields)


def check_invariants(project):
    """Return an error code when an entity violates domain constraints."""
    if not (1 <= project.modules <= 100000):
        return "BAD_VALUE"
    if not (0 <= project.loc <= 10000000):
        return "BAD_VALUE"
    if not (1 <= project.complexity <= 1000):
        return "BAD_VALUE"
    if not (1 <= project.team <= 100000):
        return "BAD_VALUE"
    return None
