"""Stateful workspace operations: policy gates, counters and replay."""

from dataclasses import replace

from domain import (
    STATUS_MERGED,
    apply_conflict,
    apply_review,
    build_workspace,
    mergeable,
)
from journal import JournalLog
from lexer import LexError
from registry import Registry


class OperationEngine:
    """Applies commands to a registry while snapshotting every mutation."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry if registry is not None else Registry()
        self.journal = journal if journal is not None else JournalLog()

    def lookup(self, eid):
        """Fetch a workspace, translating absence into NOTFOUND."""
        if not self.registry.has(eid):
            raise LexError("NOTFOUND")
        return self.registry.get(eid)

    def create(self, eid, owner, lines, priority):
        """Register a brand new OPEN workspace."""
        if self.registry.has(eid):
            raise LexError("DUP")
        try:
            workspace = build_workspace(eid, owner, lines, priority)
        except ValueError as exc:
            raise LexError("RANGE" if "priority" not in str(exc) else "ARG")
        self.journal.record("CREATE", eid, None)
        self.registry.add(workspace)
        return workspace

    def review(self, eid, amount):
        """Add reviewed lines, capping at the workspace line total."""
        workspace = self.lookup(eid)
        try:
            updated = apply_review(workspace, amount)
        except ValueError:
            raise LexError("EMPTY" if workspace.lines == 0 else "STATUS")
        self.journal.record("REVIEW", eid, workspace.snapshot())
        self.registry.put(updated)
        return updated

    def conflict(self, eid, delta):
        """Adjust the unresolved conflict counter within bounds."""
        workspace = self.lookup(eid)
        try:
            updated = apply_conflict(workspace, delta)
        except ValueError as exc:
            raise LexError("STATUS" if "status" in str(exc) else "RANGE")
        self.journal.record("CONFLICT", eid, workspace.snapshot())
        self.registry.put(updated)
        return updated

    def merge(self, eid):
        """Promote a workspace only when the merge gate holds."""
        workspace = self.lookup(eid)
        if workspace.status == STATUS_MERGED:
            raise LexError("STATUS")
        if workspace.lines == 0:
            raise LexError("EMPTY")
        if not mergeable(workspace):
            raise LexError("POLICY")
        updated = replace(workspace, status=STATUS_MERGED, rev=workspace.rev + 1)
        self.journal.record("MERGE", eid, workspace.snapshot())
        self.registry.put(updated)
        return updated

    def rollback(self, steps):
        """Undo the newest `steps` mutations; reject over-deep requests."""
        if steps < 1 or steps > self.journal.size():
            raise LexError("RANGE")
        restored = 0
        for _ in range(steps):
            entry = self.journal.pop()
            if entry is None:
                break
            if entry.prev is None:
                self.registry.remove(entry.eid)
            else:
                self.registry.put(entry.prev)
            restored += 1
        return restored

    def audit(self):
        """Compact operational summary used by REPORT-less diagnostics."""
        buckets = self.registry.status_counts()
        return "AUDIT workspaces=%d lines=%d open=%d review=%d merged=%d last=%s" % (
            self.registry.count(),
            self.registry.total_lines(),
            buckets["OPEN"],
            buckets["REVIEW"],
            buckets["MERGED"],
            self.journal.last_op(),
        )
