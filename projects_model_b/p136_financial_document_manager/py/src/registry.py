"""Indexed in-memory document repository and aggregate counters."""

from domain import clone_document


class Registry:
    """Owns the live document map and provides clone-safe access."""

    def __init__(self):
        self._docs = {}

    def count(self):
        return len(self._docs)

    def get(self, doc_id):
        return self._docs.get(doc_id)

    def contains(self, doc_id):
        return doc_id in self._docs

    def insert(self, doc):
        if doc.doc_id in self._docs:
            return False
        self._docs[doc.doc_id] = doc
        return True

    def replace(self, doc):
        if doc.doc_id not in self._docs:
            return False
        self._docs[doc.doc_id] = doc
        return True

    def delete(self, doc_id):
        if doc_id not in self._docs:
            return False
        del self._docs[doc_id]
        return True

    def records(self):
        """Return records in id order without exposing internal storage."""
        return [self._docs[key] for key in sorted(self._docs)]

    def snapshot(self):
        """Clone every record for transactional rollback storage."""
        return {key: clone_document(self._docs[key]) for key in self._docs}

    def restore(self, snapshot):
        """Replace live state with an independently cloned snapshot."""
        self._docs = {key: clone_document(snapshot[key]) for key in snapshot}

    def category_count(self, category):
        return sum(1 for doc in self._docs.values() if doc.category == category)
