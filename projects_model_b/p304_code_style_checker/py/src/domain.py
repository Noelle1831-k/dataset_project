"""Domain entities, score invariants, grades, and audit status thresholds."""

from dataclasses import dataclass

WEIGHTS = {"indent": 12, "naming": 18, "unused": 25, "docs": 30}
GRADE_CUTOFFS = (("A", 9300), ("B", 8500), ("C", 7500), ("D", 6000))
STATUSES = ("PENDING", "CLEAN", "REVIEW", "BLOCK")


@dataclass
class FileRecord:
    """One registered source file and its latest style measurements."""
    file_id: str
    path: str
    lang: str
    lines: int
    indent: int = 0
    naming: int = 0
    unused: int = 0
    docs: int = 0
    score: int = -1
    grade: str = "-"
    status: str = "PENDING"
    audits: int = 0

    def clone(self):
        """Return a value copy suitable for journal checkpoints."""
        return FileRecord(**self.__dict__)


def make_record(file_id, path, lang, lines):
    """Build a pending entity after all lexer-level checks succeeded."""
    return FileRecord(file_id=file_id, path=path, lang=lang, lines=lines)


def grade_for(score):
    """Map a basis-point score to a deterministic letter grade."""
    for grade, cutoff in GRADE_CUTOFFS:
        if score >= cutoff:
            return grade
    return "F"


def status_for(score, indent, naming, unused, docs):
    """Classify a measured file using zero-issue and score guards."""
    if indent == 0 and naming == 0 and unused == 0 and docs == 0:
        return "CLEAN"
    if score < 7000:
        return "BLOCK"
    return "REVIEW"


def apply_audit(record, counts):
    """Apply violation counts and refresh score, grade, and status in place."""
    record.indent, record.naming, record.unused, record.docs = counts
    weighted = 0
    for key, value in zip(("indent", "naming", "unused", "docs"), counts):
        weighted += WEIGHTS[key] * value
    penalty = min(10000, (weighted * 100) // record.lines)
    record.score = 10000 - penalty
    record.grade = grade_for(record.score)
    record.status = status_for(record.score, *counts)
    record.audits += 1
    return record
