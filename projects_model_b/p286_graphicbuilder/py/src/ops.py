"""Transactional operation policy for layers."""
import domain
from registry import Repository
from journal import JournalLog


class OperationEngine:
    """Applies validated mutations while recording undo snapshots."""

    def __init__(self, repo=None, journal=None):
        self.repo = repo if repo is not None else Repository()
        self.journal = journal if journal is not None else JournalLog()

    def define(self, shape_id, kind, width, height, fill):
        try:
            shape = domain.build_shape(shape_id, kind, width, height, fill)
        except ValueError:
            return (False, "ARG")
        if self.repo.find(shape_id) is not None:
            return (False, "DUPLICATE")
        self.journal.record(self.repo)
        if not self.repo.add(shape):
            self.journal.discard_last()
            return (False, "FULL")
        return (True, "OK DEFINE id=%d area=%d" % (shape.id, shape.area))

    def update(self, shape_id, field, value):
        shape = self.repo.find(shape_id)
        if shape is None:
            return (False, "NOT_FOUND")
        if not domain.validate_field(field) or not domain.validate_value(field, value):
            return (False, "ARG")
        self.journal.record(self.repo)
        if field == "w":
            shape.width = value
        elif field == "h":
            shape.height = value
        else:
            shape.fill = value
        return (True, "OK UPDATE id=%d field=%s value=%d area=%d" %
                (shape.id, field, value, shape.area))

    def remove(self, shape_id):
        if self.repo.find(shape_id) is None:
            return (False, "NOT_FOUND")
        self.journal.record(self.repo)
        self.repo.remove(shape_id)
        return (True, "OK REMOVE id=%d" % shape_id)

    def rollback(self, steps):
        if steps < 1 or steps > 8:
            return (False, "ARG")
        if not self.journal.undo(self.repo, steps):
            return (False, "EMPTY")
        return (True, "OK ROLLBACK steps=%d" % steps)
