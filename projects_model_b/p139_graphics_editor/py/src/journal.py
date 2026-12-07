"""Per-document snapshot journal with bounded multi-step rewind."""
from domain import clone_image


class JournalLog:
    """Stores pre-mutation snapshots, one stack per image id."""

    def __init__(self):
        self.history = {}

    def record(self, image):
        stack = self.history.setdefault(image.id, [])
        stack.append(clone_image(image))

    def depth(self, image_id):
        return len(self.history.get(image_id, []))

    def clear(self, image_id):
        self.history.pop(image_id, None)

    def rewind(self, registry, image_id, steps):
        """Restore a past snapshot and discard the consumed newer snapshots."""
        stack = self.history.get(image_id)
        if not stack:
            return "EMPTY"
        if steps < 1:
            return "RANGE"
        if steps > len(stack):
            return "LIMIT"
        snapshot = stack[-steps]
        del stack[-steps:]
        registry.replace(clone_image(snapshot))
        return None

    def render_depth(self, image_id):
        return "depth=%d" % self.depth(image_id)
