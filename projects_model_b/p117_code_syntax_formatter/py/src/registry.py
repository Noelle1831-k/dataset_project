"""Indexed document repository and aggregate counters."""


class Registry:
    """Primary key store; callers own policy and journal ordering."""

    def __init__(self):
        self._documents = {}
        self._language_counts = {"py": 0, "js": 0, "cpp": 0, "c": 0}

    def add(self, document):
        """Insert a unique document and update language totals."""
        if document.ident in self._documents:
            raise ValueError("exists")
        self._documents[document.ident] = document
        self._language_counts[document.lang] += 1
        return document

    def put(self, document):
        """Replace or insert a restored document while fixing counters."""
        previous = self._documents.get(document.ident)
        if previous is not None and previous.lang != document.lang:
            self._language_counts[previous.lang] -= 1
            self._language_counts[document.lang] += 1
        if previous is None:
            self._language_counts[document.lang] += 1
        self._documents[document.ident] = document
        return document

    def get(self, ident):
        """Return a live document or raise KeyError."""
        document = self._documents.get(ident)
        if document is None:
            raise KeyError(ident)
        return document

    def find(self, ident):
        """Return a document or None without raising."""
        return self._documents.get(ident)

    def remove(self, ident):
        """Delete an existing document and return it."""
        document = self.get(ident)
        del self._documents[ident]
        self._language_counts[document.lang] -= 1
        return document

    def all(self):
        """Stable snapshot of all registered documents."""
        return list(self._documents.values())

    def size(self):
        """Number of live documents."""
        return len(self._documents)

    def counts(self):
        """Copy of per-language population counters."""
        return dict(self._language_counts)
