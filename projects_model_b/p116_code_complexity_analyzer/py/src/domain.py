"""Domain entities, complexity scoring and policy constants."""

from dataclasses import dataclass, replace

RANGE = {
    "cyclomatic": (1, 1000),
    "nesting": (0, 50),
    "duplication": (0, 10000),
    "loc": (1, 100000),
}
RISK_ORDER = ("LOW", "MEDIUM", "HIGH", "CRITICAL")


@dataclass(frozen=True)
class Record:
    ident: str
    cyclomatic: int
    nesting: int
    duplication: int
    loc: int
    revisions: int = 0

    def score(self):
        """Compute the exact non-negative integer complexity score."""
        return 120 * self.cyclomatic + 90 * self.nesting + self.duplication // 25 + self.loc // 10

    def risk(self):
        """Classify score using inclusive lower bounds."""
        value = self.score()
        if value >= 4000:
            return "CRITICAL"
        if value >= 2500:
            return "HIGH"
        if value >= 1200:
            return "MEDIUM"
        return "LOW"

    def suggestions(self):
        """Return ordered refactoring advice tokens."""
        out = []
        if self.cyclomatic >= 15:
            out.append("REDUCE_BRANCHING")
        if self.nesting >= 5:
            out.append("FLATTEN_NESTING")
        if self.duplication >= 2000:
            out.append("EXTRACT_DUPLICATE")
        if self.loc >= 200:
            out.append("SPLIT_FUNCTION")
        return out or ["NONE"]


def revise(record, updates):
    """Apply a batch of metrics and count one revision."""
    changes = dict(updates)
    changes["revisions"] = record.revisions + 1
    return replace(record, **changes)
