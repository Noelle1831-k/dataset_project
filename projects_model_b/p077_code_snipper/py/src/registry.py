"""Indexed snippet repository and aggregate counters."""

from domain import tag_list


class Repository:
    """Identifier-keyed store with language and tag rollups."""

    def __init__(self):
        self._items = {}
        self._lang_counts = {}
        self._tag_counts = {}
        self._total = 0

    def _offer(self, snippet):
        self._total += 1
        self._lang_counts[snippet.lang] = self._lang_counts.get(snippet.lang, 0) + 1
        for tag in tag_list(snippet):
            self._tag_counts[tag] = self._tag_counts.get(tag, 0) + 1

    def _retract(self, snippet):
        self._total -= 1
        left = self._lang_counts.get(snippet.lang, 0) - 1
        if left:
            self._lang_counts[snippet.lang] = left
        else:
            self._lang_counts.pop(snippet.lang, None)
        for tag in tag_list(snippet):
            left = self._tag_counts.get(tag, 0) - 1
            if left:
                self._tag_counts[tag] = left
            else:
                self._tag_counts.pop(tag, None)

    def contains(self, ident):
        return ident in self._items

    def get(self, ident):
        return self._items.get(ident)

    def put(self, snippet):
        old = self._items.get(snippet.ident)
        if old is not None:
            self._retract(old)
        self._items[snippet.ident] = snippet
        self._offer(snippet)

    def replace(self, old, snippet):
        """Replace one checked record without double-counting aggregates."""
        if old.ident != snippet.ident:
            raise ValueError("identifier drift")
        self._retract(old)
        self._items[snippet.ident] = snippet
        self._offer(snippet)

    def remove(self, ident):
        old = self._items.pop(ident, None)
        if old is not None:
            self._retract(old)
        return old

    def restore(self, ident, snippet):
        if snippet is None:
            self.remove(ident)
        elif ident in self._items:
            self.replace(self._items[ident], snippet)
        else:
            self.put(snippet)

    def items(self):
        return [self._items[key] for key in sorted(self._items)]

    def count(self):
        return self._total

    def aggregate(self):
        return self._total, len(self._lang_counts), len(self._tag_counts)
