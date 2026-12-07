"""Indexed document repository and aggregate counters."""
from domain import Document


class Registry:
    """A dictionary-backed document store keyed by canonical id."""

    def __init__(self) -> None:
        self.docs: dict[str, Document] = {}

    def add(self, doc: Document) -> bool:
        if doc.doc_id in self.docs:
            return False
        self.docs[doc.doc_id] = doc
        return True

    def get(self, doc_id: str):
        return self.docs.get(doc_id)

    def remove(self, doc_id: str) -> bool:
        if doc_id not in self.docs:
            return False
        del self.docs[doc_id]
        return True

    def ordered(self) -> list[Document]:
        return [self.docs[key] for key in sorted(self.docs.keys())]

    def size(self) -> int:
        return len(self.docs)

    def active_count(self) -> int:
        total = 0
        for doc in self.docs.values():
            if doc.status == "active":
                total += 1
        return total

    def archived_count(self) -> int:
        return self.size() - self.active_count()
