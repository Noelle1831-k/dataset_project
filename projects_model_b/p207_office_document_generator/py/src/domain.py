"""Domain entities, enumerations and deterministic scoring rules."""

from dataclasses import dataclass

KINDS = ("LETTER", "MEMO", "REPORT", "SLIDES")
STYLES = ("BASIC", "PRO", "POLISHED")
STYLE_BONUS = {"BASIC": 0, "PRO": 250, "POLISHED": 500}
ALERT_SCORE = 2000
MAX_WORDS = 100000


@dataclass
class Document:
    """A single office document record."""

    doc_id: str
    kind: str
    style: str
    words: int
    tables: int
    images: int
    created: int
    updated: int


def score(doc):
    """Integer quality/complexity score for a document."""
    return doc.words * 3 + doc.tables * 150 + doc.images * 120 + STYLE_BONUS[doc.style]


def needs_alert(doc):
    """True when the score crosses the deterministic alert threshold."""
    return score(doc) >= ALERT_SCORE


def build_document(doc_id, kind, style, words, tables, images, version):
    """Construct a validated document, stamping both audit versions."""
    return Document(doc_id, kind, style, words, tables, images, version, version)


def touch(doc, version):
    """Return a copy of the document marked as edited at `version`."""
    return Document(
        doc.doc_id, doc.kind, doc.style, doc.words, doc.tables, doc.images,
        doc.created, version,
    )


def encode_snapshot(version, docs):
    """Serialize registry state for the rollback journal."""
    parts = ["v" + str(version)]
    for doc in sorted(docs, key=lambda item: item.doc_id):
        parts.append(
            "|".join([
                doc.doc_id, doc.kind, doc.style, str(doc.words),
                str(doc.tables), str(doc.images), str(doc.created),
                str(doc.updated),
            ])
        )
    return ";".join(parts)


def decode_snapshot(text):
    """Rebuild (version, documents) from a serialized journal snapshot."""
    chunks = text.split(";")
    version = int(chunks[0][1:])
    docs = {}
    for chunk in chunks[1:]:
        fields = chunk.split("|")
        doc = Document(
            fields[0], fields[1], fields[2], int(fields[3]),
            int(fields[4]), int(fields[5]), int(fields[6]), int(fields[7]),
        )
        docs[doc.doc_id] = doc
    return version, docs
