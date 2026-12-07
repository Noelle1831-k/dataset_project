"""Indexed clip repository: grid placement, counters and snapshots."""

import domain


class Registry:
    """Owns the clip index, the grid shape and the cell placements."""

    def __init__(self):
        self.clips = {}
        self.rows = 1
        self.cols = 1
        self.cells = {}

    def capacity(self):
        return domain.capacity(self.rows, self.cols)

    def clip_count(self):
        return len(self.clips)

    def cell_count(self):
        return len(self.cells)

    def has_clip(self, clip_id):
        return clip_id in self.clips

    def get_clip(self, clip_id):
        return self.clips.get(clip_id)

    def add_clip(self, clip):
        self.clips[clip.clip_id] = clip

    def cell_of(self, clip_id):
        for index in self.cells:
            if self.cells[index] == clip_id:
                return index
        return None

    def drop_clip(self, clip_id):
        """Remove a clip and any cell that referenced it."""
        if clip_id not in self.clips:
            return False
        del self.clips[clip_id]
        stale = [index for index, owner in self.cells.items() if owner == clip_id]
        for index in stale:
            del self.cells[index]
        return True

    def place(self, index, clip_id):
        """Bind a clip to a cell, relocating it from any previous cell."""
        previous = self.cell_of(clip_id)
        if previous is not None and previous != index:
            del self.cells[previous]
        self.cells[index] = clip_id
        return previous

    def clear_cell(self, index):
        if index in self.cells:
            del self.cells[index]

    def resize(self, rows, cols):
        """Adopt a grid shape and evict cells that fall outside it."""
        self.rows = rows
        self.cols = cols
        limit = self.capacity()
        stale = [index for index in self.cells if index >= limit]
        for index in stale:
            del self.cells[index]
        return len(stale)

    def snapshot(self):
        """Capture an immutable-enough copy for journal replay."""
        return {
            "clips": dict(self.clips),
            "rows": self.rows,
            "cols": self.cols,
            "cells": dict(self.cells),
        }

    def restore(self, snapshot):
        self.clips = dict(snapshot["clips"])
        self.rows = snapshot["rows"]
        self.cols = snapshot["cols"]
        self.cells = dict(snapshot["cells"])
