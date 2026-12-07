"""Document entities, lifecycle constants, and integer metrics."""
from dataclasses import dataclass

THEMES = ("light", "dark", "solar", "mono")
STATUSES = ("active", "archived")


@dataclass
class Document:
    """A mutable editor document; all counters derive from text plus revision."""
    doc_id: str
    title: str
    theme: str
    status: str
    text: str
    revision: int

    def chars(self) -> int:
        return len(self.text)

    def words(self) -> int:
        return word_count(self.text)

    def lines(self) -> int:
        return line_count(self.text)

    def score(self) -> int:
        return self.chars() + 4 * self.words() + 2 * self.revision


def word_count(text: str) -> int:
    """Count whitespace-separated runs."""
    total = 0
    for token in text.split():
        if token:
            total += 1
    return total


def line_count(text: str) -> int:
    if not text:
        return 0
    return text.count("\n") + 1


def document_score(doc: Document) -> int:
    return doc.score()


def build_document(doc_id: str, title: str, theme: str, status: str, text: str) -> Document:
    """Construct a document after protocol validation."""
    return Document(doc_id, title, theme, status, text, 0)


def canonical_fields(doc: Document) -> str:
    """Render the reusable document field block."""
    return (
        "id=%s title=%s theme=%s status=%s rev=%d chars=%d words=%d score=%d"
        % (doc.doc_id, doc.title, doc.theme, doc.status, doc.revision,
           doc.chars(), doc.words(), doc.score())
    )
