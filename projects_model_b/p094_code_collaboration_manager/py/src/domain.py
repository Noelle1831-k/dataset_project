"""Workspace entity, status vocabulary and invariant helpers."""

from dataclasses import dataclass, replace

STATUS_OPEN = "OPEN"
STATUS_REVIEW = "REVIEW"
STATUS_MERGED = "MERGED"
KNOWN_STATUSES = (STATUS_OPEN, STATUS_REVIEW, STATUS_MERGED)

MIN_LINES = 0
MAX_LINES = 200000
MIN_PRIORITY = 1
MAX_PRIORITY = 5
MAX_CONFLICTS = 1000


@dataclass
class Workspace:
    """One shared code workspace tracked by the review ledger."""

    eid: str
    owner: str
    lines: int
    priority: int
    reviewed: int = 0
    conflicts: int = 0
    status: str = STATUS_OPEN
    rev: int = 1

    def snapshot(self):
        """Return an immutable-style copy for the journal."""
        return replace(self)

    def coverage_bp(self):
        """Reviewed-line coverage expressed in integer basis points."""
        if self.lines <= 0:
            return 0
        return (self.reviewed * 10000) // self.lines


def build_workspace(eid, owner, lines, priority):
    """Construct a fresh OPEN workspace after range checks."""
    if lines < MIN_LINES or lines > MAX_LINES:
        raise ValueError("lines")
    if priority < MIN_PRIORITY or priority > MAX_PRIORITY:
        raise ValueError("priority")
    if lines == 0:
        return Workspace(eid=eid, owner=owner, lines=0, priority=priority)
    return Workspace(eid=eid, owner=owner, lines=lines, priority=priority)


def apply_review(workspace, amount):
    """Return a copy whose reviewed-line counter is capped at lines."""
    if workspace.lines == 0:
        raise ValueError("empty")
    if workspace.status == STATUS_MERGED:
        raise ValueError("status")
    reviewed = workspace.reviewed + amount
    if reviewed > workspace.lines:
        reviewed = workspace.lines
    status = STATUS_REVIEW if reviewed > 0 else workspace.status
    return replace(workspace, reviewed=reviewed, status=status, rev=workspace.rev + 1)


def apply_conflict(workspace, delta):
    """Return a copy with an adjusted unresolved-conflict counter."""
    if workspace.status == STATUS_MERGED:
        raise ValueError("status")
    conflicts = workspace.conflicts + delta
    if conflicts < 0:
        raise ValueError("range")
    if conflicts > MAX_CONFLICTS:
        raise ValueError("range")
    return replace(workspace, conflicts=conflicts, rev=workspace.rev + 1)


def mergeable(workspace):
    """True when the merge gate is satisfied: reviewed, clean, non-empty."""
    if workspace.lines == 0:
        return False
    if workspace.conflicts != 0:
        return False
    return workspace.reviewed >= workspace.lines
