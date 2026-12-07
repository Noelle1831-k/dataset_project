"""Domain entities, constants and invariant checks for style documents."""

from dataclasses import dataclass

STATUS_RAW = "RAW"
GRADE_CLEAN = "CLEAN"
GRADE_WARN = "WARN"
GRADE_COMPLEX = "COMPLEX"
VALID_GRADES = (GRADE_CLEAN, GRADE_WARN, GRADE_COMPLEX)


def classify(score):
    """Map an integer score to the stable grade bands."""
    if score >= 80:
        return GRADE_CLEAN
    if score >= 50:
        return GRADE_WARN
    return GRADE_COMPLEX


@dataclass
class Document:
    """Mutable styled-source record, copied at every journal boundary."""
    ident: str
    lang: str
    indent: int
    code: str
    revision: int = 1
    status: str = STATUS_RAW
    score: int = 0
    lines: int = 0
    depth: int = 0
    grade: str = STATUS_RAW

    def clone(self):
        """Return a detached snapshot for the journal."""
        return Document(self.ident, self.lang, self.indent, self.code,
                        self.revision, self.status, self.score,
                        self.lines, self.depth, self.grade)

    def is_formatted(self):
        """Whether formatting metrics are present."""
        return self.status == "FORMATTED"


def build_document(ident, lang, indent, code):
    """Construct and validate a fresh raw document."""
    doc = Document(ident=ident, lang=lang, indent=indent, code=code)
    validate(doc)
    return doc


def update_document(doc, code=None, indent=None):
    """Apply validated field changes and advance the revision."""
    next_code = doc.code if code is None else code
    next_indent = doc.indent if indent is None else indent
    if next_indent < 2 or next_indent > 8:
        raise ValueError("indent")
    if not next_code or len(next_code) > 160:
        raise ValueError("code")
    doc.code = next_code
    doc.indent = next_indent
    doc.revision += 1
    doc.status = STATUS_RAW
    doc.score = 0
    doc.lines = 0
    doc.depth = 0
    doc.grade = STATUS_RAW
    validate(doc)
    return doc


def validate(doc):
    """Check entity invariants after construction or mutation."""
    if not doc.ident or len(doc.ident) > 16:
        raise ValueError("id")
    if doc.lang not in ("py", "js", "cpp", "c"):
        raise ValueError("lang")
    if doc.indent < 2 or doc.indent > 8:
        raise ValueError("indent")
    if not doc.code or len(doc.code) > 160:
        raise ValueError("code")
    if doc.revision < 1:
        raise ValueError("revision")
    return doc
