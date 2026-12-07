"""Indexed document repository and audit-version counter."""

from domain import encode_snapshot


class Registry:
    """Insertion-ordered-by-id store for document entities."""

    def __init__(self):
        self._docs = {}
        self.version = 0

    def exists(self, doc_id):
        return doc_id in self._docs

    def get(self, doc_id):
        return self._docs.get(doc_id)

    def add(self, doc):
        self._docs[doc.doc_id] = doc

    def remove(self, doc_id):
        self._docs.pop(doc_id, None)

    def count(self):
        return len(self._docs)

    def docs(self):
        """All documents in deterministic id order."""
        return [self._docs[key] for key in sorted(self._docs)]

    def bump(self):
        self.version += 1
        return self.version

    def snapshot(self):
        return encode_snapshot(self.version, self.docs())

    def restore(self, version, docs):
        self.version = version
        self._docs = dict(docs)

    def total_words(self):
        return sum(doc.words for doc in self._docs.values())

    def total_score(self):
        from domain import score
        return sum(score(doc) for doc in self._docs.values())
