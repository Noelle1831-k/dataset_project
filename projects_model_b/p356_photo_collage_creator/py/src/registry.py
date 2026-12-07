"""Indexed canvas repository and placement lookup helpers."""
from domain import EngineError


class Repository:
    """Owns all canvases and enforces identifier uniqueness."""

    def __init__(self):
        self.canvases = {}

    def add_canvas(self, canvas):
        """Insert a fresh canvas or reject a duplicate identifier."""
        if canvas.canvas_id in self.canvases:
            raise EngineError("DUP")
        self.canvases[canvas.canvas_id] = canvas
        return canvas

    def canvas(self, canvas_id):
        """Look up a required canvas by identifier."""
        found = self.canvases.get(canvas_id)
        if found is None:
            raise EngineError("NOT_FOUND")
        return found

    def image(self, canvas, image_id):
        """Look up a required placement inside one canvas."""
        found = canvas.placements.get(image_id)
        if found is None:
            raise EngineError("NOT_FOUND")
        return found

    def add_image(self, canvas, placement):
        """Attach a placement while preventing repeated image ids."""
        if placement.image_id in canvas.placements:
            raise EngineError("DUP")
        canvas.placements[placement.image_id] = placement
        return placement

    def drop_image(self, canvas, image_id):
        """Remove an existing placement and return it."""
        placement = self.image(canvas, image_id)
        del canvas.placements[image_id]
        return placement

    def total_images(self):
        """Return the aggregate number of placements across canvases."""
        total = 0
        for canvas in self.canvases.values():
            total += len(canvas.placements)
        return total
