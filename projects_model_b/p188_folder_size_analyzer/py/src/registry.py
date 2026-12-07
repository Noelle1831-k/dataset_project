"""Indexed folder repository and aggregate counter helpers."""
from domain import Folder, ROOT, parent_label


class Registry:
    """Insertion-independent map of folder id -> Folder entity."""

    def __init__(self):
        self._items = {}

    def lookup(self, fid):
        return self._items.get(fid)

    def add(self, folder):
        self._items[folder.fid] = folder

    def remove(self, fid):
        self._items.pop(fid, None)

    def update(self, fid, size, files):
        folder = self._items[fid]
        folder.size = size
        folder.files = files

    def count(self):
        return len(self._items)

    def entries(self, parent=None):
        items = list(self._items.values())
        if parent is None:
            return items
        return [f for f in items if f.parent == parent]

    def child_stats(self, parent):
        kids = self.entries(parent)
        return len(kids), sum(kid.size for kid in kids)

    def total_bytes(self):
        return sum(f.size for f in self._items.values())

    def total_files(self):
        return sum(f.files for f in self._items.values())

    def render_parent(self, folder):
        return parent_label(folder.parent)
