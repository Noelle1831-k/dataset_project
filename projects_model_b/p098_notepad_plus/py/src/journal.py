"""Edit snapshots and deterministic rollback replay."""
from dataclasses import dataclass
from domain import Document


@dataclass
class Snapshot:
    """The complete mutable state captured before one edit."""
    text: str
    revision: int
    status: str
    action: str


class JournalLog:
    """Per-document LIFO history of pre-edit snapshots."""

    def __init__(self) -> None:
        self.entries: dict[str, list[Snapshot]] = {}

    def record(self, doc: Document, action: str) -> None:
        stack = self.entries.setdefault(doc.doc_id, [])
        stack.append(Snapshot(doc.text, doc.revision, doc.status, action))

    def history(self, doc_id: str) -> int:
        return len(self.entries.get(doc_id, []))

    def undo(self, doc: Document, steps: int) -> int:
        """Restore up to steps snapshots and return the number replayed."""
        stack = self.entries.get(doc.doc_id, [])
        if len(stack) < steps:
            return 0
        for _ in range(steps):
            snapshot = stack.pop()
            doc.text = snapshot.text
            doc.revision = snapshot.revision
            doc.status = snapshot.status
        return steps

    def discard(self, doc_id: str) -> None:
        self.entries.pop(doc_id, None)
