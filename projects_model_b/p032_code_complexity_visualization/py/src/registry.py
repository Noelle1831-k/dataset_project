"""Indexed snippet repository with language counters."""
from domain import LANGS


class Repository:
    """Dictionary-backed entity store; ids are the primary key."""

    def __init__(self):
        self._items = {}
        self._seq = 0
        self._lang_counts = {lang: 0 for lang in LANGS}

    def next_seq(self):
        """Allocate the monotonic registration sequence."""
        self._seq += 1
        return self._seq

    def get(self, ident):
        return self._items.get(ident)

    def contains(self, ident):
        return ident in self._items

    def put(self, snippet):
        """Insert or replace an entity, keeping language totals exact."""
        old = self._items.get(snippet.ident)
        if old is not None:
            self._lang_counts[old.lang] -= 1
        self._items[snippet.ident] = snippet
        self._lang_counts[snippet.lang] += 1

    def remove(self, ident):
        snippet = self._items.pop(ident, None)
        if snippet is not None:
            self._lang_counts[snippet.lang] -= 1
        return snippet

    def count(self):
        return len(self._items)

    def lang_count(self, lang):
        return self._lang_counts.get(lang, 0)

    def all_items(self):
        """Return entities in stable id order."""
        return [self._items[key] for key in sorted(self._items)]

    def total_loc(self):
        return sum(item.loc for item in self._items.values())

    def total_cyclo(self):
        return sum(item.cyclo for item in self._items.values())
