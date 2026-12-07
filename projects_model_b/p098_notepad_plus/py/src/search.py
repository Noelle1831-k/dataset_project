"""Predicate filtering, multi-key sorting, and ranked retrieval."""
from typing import Dict, List, Optional, Tuple
from domain import Document, canonical_fields
import lexer

Result = Tuple[bool, List[str], Optional[str]]


def _matches(doc: Document, query: str, theme: str, status: str) -> bool:
    if theme and doc.theme != theme:
        return False
    if status and doc.status != status:
        return False
    if not query:
        return True
    needle = lexer.decode_text(query).lower()
    raw = query.lower()
    display_title = doc.title.replace("_", " ").lower()
    return (needle in doc.text.lower() or needle in display_title
            or raw in doc.title.lower())


def _sort_value(doc: Document, metric: str) -> int:
    if metric == "score":
        return doc.score()
    if metric == "chars":
        return doc.chars()
    if metric == "words":
        return doc.words()
    return doc.revision


def search_documents(docs: List[Document], fields: Dict[str, str]) -> Result:
    """Apply filters, stable multi-key ordering, and a bounded result set."""
    allowed = {"query", "theme", "status", "sort", "order", "limit"}
    if not lexer.clean_keys(fields, allowed):
        return False, [], "ARG"
    query = fields.get("query", "")
    theme = fields.get("theme", "")
    status = fields.get("status", "")
    sort = fields.get("sort", "id")
    order = fields.get("order", "asc")
    if not lexer.text_token_ok(query):
        return False, [], "RANGE"
    if theme and not lexer.theme_ok(theme):
        return False, [], "DOMAIN"
    if status and not lexer.status_ok(status):
        return False, [], "DOMAIN"
    if sort not in ("id", "chars", "words", "score", "revision"):
        return False, [], "ARG"
    if order not in ("asc", "desc"):
        return False, [], "ARG"
    limit = lexer.parse_int(fields.get("limit", "10"), 1, 50)
    if limit is None:
        return False, [], "ARG"
    matched = [doc for doc in docs if _matches(doc, query, theme, status)]
    if sort == "id":
        ranked = sorted(matched, key=lambda doc: doc.doc_id, reverse=(order == "desc"))
    else:
        ranked = sorted(matched, key=lambda doc: doc.doc_id)
        ranked = sorted(ranked, key=lambda doc: _sort_value(doc, sort),
                        reverse=(order == "desc"))
    shown = ranked[:limit]
    lines = ["OK SEARCH count=%d shown=%d" % (len(ranked), len(shown))]
    for doc in shown:
        lines.append("DOC " + canonical_fields(doc))
    return True, lines, None


def leaderboard(docs: List[Document], fields: Dict[str, str]) -> Result:
    """Return a deterministic descending top-K ranking."""
    allowed = {"metric", "theme", "limit"}
    if not lexer.clean_keys(fields, allowed):
        return False, [], "ARG"
    metric = fields.get("metric", "score")
    theme = fields.get("theme", "")
    if metric not in ("score", "chars", "words", "revision"):
        return False, [], "ARG"
    if theme and not lexer.theme_ok(theme):
        return False, [], "DOMAIN"
    limit = lexer.parse_int(fields.get("limit", "5"), 1, 20)
    if limit is None:
        return False, [], "ARG"
    eligible = [doc for doc in docs if not theme or doc.theme == theme]
    ordered = sorted(eligible, key=lambda doc: (-_sort_value(doc, metric), doc.doc_id))
    lines = ["OK LEADERBOARD count=%d" % len(ordered)]
    for rank, doc in enumerate(ordered[:limit], start=1):
        lines.append("RANK rank=%d id=%s value=%d" % (
            rank, doc.doc_id, _sort_value(doc, metric)))
    return True, lines, None
