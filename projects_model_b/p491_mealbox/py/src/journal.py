from dataclasses import dataclass

try:
    from .domain import DomainError
except ImportError:
    from domain import DomainError


@dataclass
class Snapshot:
    version: int
    day: int
    window: int
    selections: dict


class JournalLog:
    """Per-subscriber undo stack of pre-mutation state."""

    def __init__(self):
        self.histories = {}

    def capture(self, user):
        stack = self.histories.setdefault(user.uid, [])
        stack.append(
            Snapshot(
                version=user.version,
                day=user.day,
                window=user.window,
                selections=dict(user.selections),
            )
        )

    def restore(self, user):
        stack = self.histories.get(user.uid, [])
        if not stack:
            raise DomainError("EMPTY")
        snap = stack.pop()
        user.version = snap.version
        user.day = snap.day
        user.window = snap.window
        user.selections = dict(snap.selections)
        return snap

    def depth(self, uid):
        return len(self.histories.get(uid, []))
