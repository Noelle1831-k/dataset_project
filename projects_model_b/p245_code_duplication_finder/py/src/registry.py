"""Indexed repository of source files with stable token interning."""

from domain import MAX_FILES, MAX_TOKEN_POOL, SourceFile


class Repository:
    """Name-indexed file store plus a shared normalized-token pool."""

    def __init__(self):
        self._files = {}
        self._pool = {}
        self._words = []

    def intern(self, word):
        """Return a stable token id, or -1 once the pool is exhausted."""
        ident = self._pool.get(word)
        if ident is not None:
            return ident
        if len(self._words) >= MAX_TOKEN_POOL:
            return -1
        ident = len(self._words)
        self._pool[word] = ident
        self._words.append(word)
        return ident

    def word(self, ident):
        """Resolve an interned token id back to its text."""
        if ident < 0 or ident >= len(self._words):
            return "?"
        return self._words[ident]

    def size(self):
        return len(self._files)

    def has(self, name):
        return name in self._files

    def get(self, name):
        return self._files.get(name)

    def names(self):
        return sorted(self._files)

    def files_in_order(self):
        """Snapshot pairs (name, token ids) in ascending name order."""
        return [(name, self._files[name].token_ids) for name in sorted(self._files)]

    def add(self, entry):
        if len(self._files) >= MAX_FILES or entry.name in self._files:
            return False
        self._files[entry.name] = entry
        return True

    def drop(self, name):
        return self._files.pop(name, None) is not None

    def set_tokens(self, name, token_ids):
        entry = self._files.get(name)
        if entry is None:
            return False
        entry.token_ids = list(token_ids)
        return True

    def restore(self, entry):
        self._files[entry.name] = SourceFile(entry.name, list(entry.token_ids))
        return True

    def total_tokens(self):
        return sum(entry.token_count() for entry in self._files.values())
