"""Indexed repository of layouts, frame lookups and aggregate counters."""

import domain


class LayoutRegistry:
    """Owns every layout and exposes keyed frame access."""

    def __init__(self):
        self._layouts = {}
        self.mutations = 0
        self.created = 0

    def create(self, ident, width, height):
        """Insert a new layout, returning None when the id is taken."""
        if ident in self._layouts:
            return None
        layout = domain.build_layout(ident, width, height)
        self._layouts[ident] = layout
        self.created += 1
        return layout

    def get(self, ident):
        """Return the layout or None without raising."""
        return self._layouts.get(ident)

    def frame(self, layout, photo):
        """Return one frame by photo id, or None."""
        return layout.frames.get(photo)

    def has_frame(self, layout, photo):
        """Boolean presence check used before duplicate detection."""
        return photo in layout.frames

    def put(self, layout, frame):
        """Insert or replace a frame and count the placement."""
        layout.frames[frame.photo] = frame
        return frame

    def drop(self, layout, photo):
        """Remove a frame if present and report whether it existed."""
        if photo not in layout.frames:
            return False
        del layout.frames[photo]
        return True

    def frame_count(self, layout):
        """Number of frames currently held by one layout."""
        return len(layout.frames)

    def layout_count(self):
        """Number of live layouts in the repository."""
        return len(self._layouts)

    def total_frames(self):
        """Sum of frames across every layout."""
        return sum(len(layout.frames) for layout in self._layouts.values())

    def touch(self):
        """Advance the applied-mutation counter by one."""
        self.mutations += 1
        return self.mutations
