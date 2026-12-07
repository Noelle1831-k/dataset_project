"""Stateful mutation policy for profiler records."""

from domain import alert_line, build_profile


class OperationEngine:
    """Applies register/update/remove/rollback with journal snapshots."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        """Create a unique profile and journal its insertion."""
        profile = build_profile(args["id"], args["cpu"], args["mem"],
                                args["io"], args["calls"])
        if not self.repository.register(profile):
            return ["ERR DUPLICATE"]
        self.journal.record_register(profile.id)
        lines = ["OK REGISTER id=%s" % profile.id]
        alert = alert_line(profile)
        if alert is not None:
            lines.append(alert)
        return lines

    def update(self, args):
        """Replace one metric while preserving the prior snapshot."""
        before = self.repository.get(args["id"])
        if before is None:
            return ["ERR NOT_FOUND"]
        after = before.with_metric(args["field"], args["value"])
        self.repository.replace(after)
        self.journal.record_update(before)
        lines = ["OK UPDATE id=%s %s=%d" %
                 (after.id, args["field"], args["value"])]
        alert = alert_line(after)
        if alert is not None:
            lines.append(alert)
        return lines

    def remove(self, args):
        """Remove an existing profile and retain it for undo."""
        before = self.repository.remove(args["id"])
        if before is None:
            return ["ERR NOT_FOUND"]
        self.journal.record_remove(before)
        return ["OK REMOVE id=%s" % before.id]

    def rollback(self, args):
        """Undo a bounded number of successful mutations."""
        undone = self.journal.undo(self.repository, args["steps"])
        return ["OK ROLLBACK undone=%d remaining=%d" %
                (undone, self.journal.remaining())]
