"""Stateful collage mutation policies and transactional operations."""
from domain import (MAX_BORDER, EngineError, fits_canvas, make_canvas,
                    make_placement, validate_rotation)
from journal import JournalLog
from registry import Repository


class OperationEngine:
    """Coordinates repository changes with journal recording."""

    def __init__(self, repository=None, journal=None):
        self.repository = repository if repository is not None else Repository()
        self.journal = journal if journal is not None else JournalLog()

    def create(self, canvas_id, width, height, background):
        """Create a canvas and register it globally."""
        canvas = make_canvas(canvas_id, width, height, background)
        return self.repository.add_canvas(canvas)

    def place(self, canvas_id, image_id, x, y, w, h):
        """Add a non-overlapping-by-policy placement transactionally."""
        canvas = self.repository.canvas(canvas_id)
        placement = make_placement(canvas, image_id, x, y, w, h)
        if image_id in canvas.placements:
            raise EngineError("DUP")
        self.journal.record(canvas)
        return self.repository.add_image(canvas, placement)

    def adjust(self, canvas_id, image_id, field, value):
        """Validate and apply one presentation/geometry field atomically."""
        canvas = self.repository.canvas(canvas_id)
        placement = self.repository.image(canvas, image_id)
        if field == "rotation":
            validate_rotation(value)
        elif field == "border":
            if value > MAX_BORDER:
                raise EngineError("RANGE")
        elif field in ("x", "y", "w", "h"):
            x, y, w, h = placement.x, placement.y, placement.w, placement.h
            if field == "x":
                x = value
            elif field == "y":
                y = value
            elif field == "w":
                w = value
            else:
                h = value
            if not fits_canvas(canvas, x, y, w, h):
                raise EngineError("RANGE")
        else:
            raise EngineError("ARG")
        self.journal.record(canvas)
        if field == "rotation":
            placement.rotation = value
        elif field == "border":
            placement.border = value
        else:
            setattr(placement, field, value)
        return field, value

    def remove(self, canvas_id, image_id):
        """Delete a placement and retain a rollback checkpoint."""
        canvas = self.repository.canvas(canvas_id)
        placement = self.repository.image(canvas, image_id)
        self.journal.record(canvas)
        return self.repository.drop_image(canvas, image_id)

    def rollback(self, canvas_id, steps):
        """Reverse one or more successful mutations."""
        canvas = self.repository.canvas(canvas_id)
        count = self.journal.rollback(canvas, steps)
        return count
