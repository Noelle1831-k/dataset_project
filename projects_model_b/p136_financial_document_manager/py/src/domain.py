"""Domain entities, status constants, and invariant constructors."""

from dataclasses import dataclass

ACTIVE = "ACTIVE"
DUE = "DUE"
EXPIRED = "EXPIRED"


@dataclass
class Document:
    """A financial record with immutable identity and mutable policy fields."""

    doc_id: str
    category: str
    amount: int
    retention: int
    security: int
    version: int = 1


def build_document(doc_id, category, amount, retention, security):
    """Build a document after checking all domain invariants."""
    if not doc_id or not category:
        return None
    if amount < 0 or retention < 0 or security < 1 or security > 5:
        return None
    return Document(doc_id, category, amount, retention, security, 1)


def with_policy(doc, amount, retention, security):
    """Return a new revision carrying replacement numeric attributes."""
    if amount < 0 or retention < 0 or security < 1 or security > 5:
        return None
    return Document(doc.doc_id, doc.category, amount, retention, security, doc.version + 1)


def status_for(doc, day):
    """Classify retention against the report day using exact boundaries."""
    if doc.retention < day:
        return EXPIRED
    if doc.retention == day:
        return DUE
    return ACTIVE


def clone_document(doc):
    """Copy a record so registry snapshots cannot alias live state."""
    return Document(doc.doc_id, doc.category, doc.amount, doc.retention,
                    doc.security, doc.version)


def document_key(doc):
    """Provide a stable identity key for sorted output."""
    return doc.doc_id
