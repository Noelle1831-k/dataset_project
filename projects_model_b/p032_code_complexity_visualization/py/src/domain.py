"""Snippet entities, constants, and exact integer risk grading."""
from dataclasses import dataclass

LANGS = ("c", "cpp", "js", "py")
GRADES = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
GRADE_RANK = {"LOW": 0, "MEDIUM": 1, "HIGH": 2, "CRITICAL": 3}
GRADE_BOUNDS = ((7500, "CRITICAL"), (5500, "HIGH"), (3000, "MEDIUM"))


@dataclass(frozen=True)
class Snippet:
    """Immutable registered code snippet."""

    ident: str
    lang: str
    loc: int
    cyclo: int
    depth: int
    dup: int
    seq: int
    risk: int
    grade: str

    def snapshot(self):
        """Return a plain dictionary suitable for journal storage."""
        return {"ident": self.ident, "lang": self.lang, "loc": self.loc,
                "cyclo": self.cyclo, "depth": self.depth, "dup": self.dup,
                "seq": self.seq, "risk": self.risk, "grade": self.grade}


def valid_id(ident):
    """Identifiers are short and contain no protocol separators."""
    if not 1 <= len(ident) <= 32:
        return False
    return all(ch.isascii() and (ch.isalnum() or ch in "_-") for ch in ident)


def compute_risk(loc, cyclo, depth, dup):
    """Compute the deterministic 0..10000 complexity score."""
    dup_rate = (dup * 10000) // loc
    score = 100
    score += min(5000, (cyclo - 1) * 320)
    score += min(2500, depth * 360)
    score += min(1500, (dup_rate * 1500) // 10000)
    score += min(1000, (loc // 10) * 40)
    return min(10000, score)


def grade_for(risk):
    """Map a risk score to its inclusive grade band."""
    for floor, name in GRADE_BOUNDS:
        if risk >= floor:
            return name
    return "LOW"


def build_snippet(ident, lang, metrics, seq):
    """Create a validated immutable snippet from decoded metrics."""
    risk = compute_risk(metrics["loc"], metrics["cyclo"],
                        metrics["depth"], metrics["dup"])
    return Snippet(ident, lang, metrics["loc"], metrics["cyclo"],
                   metrics["depth"], metrics["dup"], seq, risk,
                   grade_for(risk))


def revised_snippet(current, changes):
    """Apply an already decoded partial metric update."""
    merged = {"loc": current.loc, "cyclo": current.cyclo,
              "depth": current.depth, "dup": current.dup}
    merged.update(changes)
    return build_snippet(current.ident, current.lang, merged, current.seq)


def from_snapshot(data):
    """Rehydrate a journal snapshot after a rollback."""
    risk = compute_risk(data["loc"], data["cyclo"], data["depth"], data["dup"])
    return Snippet(data["ident"], data["lang"], data["loc"], data["cyclo"],
                   data["depth"], data["dup"], data["seq"], risk,
                   grade_for(risk))
