"""Immutable project entities, risk policy and canonical status derivation."""

from dataclasses import dataclass, replace

BUDGET_MAX = 1000000000000
DEADLINE_MAX = 100000
PROGRESS_MAX = 10000
RISK_CRITICAL = 7000
RISK_WATCH = 3500


@dataclass(frozen=True)
class Project:
    """One monitored project with exact integer accounting."""

    ident: str
    budget: int
    deadline: int
    progress: int
    spent: int


def clamp(value, low, high):
    """Clamp an integer into a closed range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def deadline_pressure(project):
    """Map remaining deadline slack to a deterministic risk weight."""
    if project.progress >= PROGRESS_MAX:
        return 0
    if project.deadline <= 10:
        return 2500
    if project.deadline <= 30:
        return 1200
    if project.deadline <= 90:
        return 500
    return 0


def overspend_bp(project):
    """Return overspend in basis points, floored at zero."""
    extra = project.spent - project.budget
    if extra <= 0:
        return 0
    return (extra * 10000) // project.budget


def risk_score(project):
    """Compute the integer 0..10000 portfolio risk score."""
    deficit = PROGRESS_MAX - project.progress
    budget_risk = min(5000, overspend_bp(project) // 2)
    raw = deficit // 2 + budget_risk + deadline_pressure(project)
    if project.progress >= PROGRESS_MAX:
        raw = min(raw, 2500)
    return clamp(raw, 0, 10000)


def derive_status(project):
    """Classify a project using progress first and risk thresholds second."""
    if project.progress >= PROGRESS_MAX:
        return "done"
    risk = risk_score(project)
    if risk >= RISK_CRITICAL:
        return "critical"
    if risk >= RISK_WATCH:
        return "watch"
    return "healthy"


def build_project(ident, budget, deadline):
    """Build a newly registered project at zero progress and spend."""
    return Project(ident=ident, budget=budget, deadline=deadline, progress=0, spent=0)


def apply_update(project, progress_delta, spend_delta):
    """Return a new project after bounded progress and spend changes."""
    progress = clamp(project.progress + progress_delta, 0, PROGRESS_MAX)
    spent = max(0, project.spent + spend_delta)
    return replace(project, progress=progress, spent=spent)
