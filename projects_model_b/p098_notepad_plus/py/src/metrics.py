"""Integer statistical rollups and canonical report rendering."""
from typing import Dict, List, Optional, Tuple
from domain import Document
import lexer
from journal import JournalLog
from registry import Registry

Result = Tuple[bool, List[str], Optional[str]]


def median_lower(values: List[int]) -> int:
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile_p90(values: List[int]) -> int:
    """Nearest-rank p90 with deterministic integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[index]


def global_report(registry: Registry) -> List[str]:
    docs = registry.ordered()
    chars = sum(doc.chars() for doc in docs)
    words = sum(doc.words() for doc in docs)
    values = [doc.chars() for doc in docs]
    mean = chars // len(docs) if docs else 0
    if docs:
        top = min(docs, key=lambda doc: (-doc.score(), doc.doc_id)).doc_id
    else:
        top = "-"
    return ["OK REPORT docs=%d active=%d archived=%d chars=%d words=%d mean=%d median=%d p90=%d top=%s"
            % (len(docs), registry.active_count(), registry.archived_count(),
               chars, words, mean, median_lower(values), percentile_p90(values), top)]


def document_report(doc: Document, journal: JournalLog) -> List[str]:
    return ["OK REPORT id=%s chars=%d words=%d lines=%d score=%d rev=%d history=%d"
            % (doc.doc_id, doc.chars(), doc.words(), doc.lines(), doc.score(),
               doc.revision, journal.history(doc.doc_id))]


def report(registry: Registry, journal: JournalLog, fields: Dict[str, str]) -> Result:
    allowed = {"id"}
    if not lexer.clean_keys(fields, allowed):
        return False, [], "ARG"
    if "id" in fields:
        doc = registry.get(fields["id"])
        if doc is None:
            return False, [], "NOT_FOUND"
        return True, document_report(doc, journal), None
    return True, global_report(registry), None
