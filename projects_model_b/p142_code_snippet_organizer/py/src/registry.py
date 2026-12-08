"""Indexed snippet repository with per-language counters."""


class Registry:
    """Primary keyed store plus a language tally kept in lock-step."""

    def __init__(self):
        self.items = {}
        self.langs = {}

    def get(self, sid):
        """Lookup that never raises for unknown keys."""
        return self.items.get(sid)

    def has(self, sid):
        return sid in self.items

    def count(self):
        return len(self.items)

    def put(self, snippet):
        """Insert or replace a snippet, repairing the language tally."""
        previous = self.items.get(snippet.sid)
        if previous is not None:
            self.release(previous.lang)
        self.items[snippet.sid] = snippet
        self.langs[snippet.lang] = self.langs.get(snippet.lang, 0) + 1
        return previous

    def delete(self, sid):
        """Remove one snippet; returns the evicted record or None."""
        previous = self.items.pop(sid, None)
        if previous is None:
            return None
        self.release(previous.lang)
        return previous

    def release(self, lang):
        """Decrement a counter and drop the bucket at zero."""
        left = self.langs.get(lang, 0) - 1
        if left <= 0:
            self.langs.pop(lang, None)
        else:
            self.langs[lang] = left

    def lang_count(self, lang):
        return self.langs.get(lang, 0)

    def lang_pairs(self):
        """Ascending (lang, count) pairs for REPORT."""
        return sorted(self.langs.items())

    def records(self):
        """Snapshot of live entities; caller may sort it freely."""
        return list(self.items.values())
