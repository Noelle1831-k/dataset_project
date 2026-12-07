"""Predicate filtering, range scanning and leaderboard ranking."""

from domain import score
from lexer import LexError, parse_int, parse_pairs


class SearchError(ValueError):
    """Filter/rank argument failure mapped to ERR codes."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def matches(doc, kind, style, min_words):
    """Conjunction of the optional filter predicates."""
    if kind is not None and doc.kind != kind:
        return False
    if style is not None and doc.style != style:
        return False
    if min_words is not None and doc.words < min_words:
        return False
    return True


def apply_filter(registry, args):
    """Filter documents and emit id-ordered DOC lines."""
    pairs = parse_pairs(args, {"kind", "style", "minwords"})
    kind = pairs.get("kind")
    style = pairs.get("style")
    min_words = None
    if "minwords" in pairs:
        min_words = parse_int(pairs["minwords"], 0, 100000)
    lines = []
    for doc in registry.docs():
        if matches(doc, kind, style, min_words):
            lines.append("DOC id=%s score=%d" % (doc.doc_id, score(doc)))
    return ["OK filter count=%d" % len(lines)] + lines


def rank_documents(registry, limit):
    """Score-desc, id-asc ordering restricted to the top `limit`."""
    ordered = sorted(registry.docs(), key=lambda doc: (-score(doc), doc.doc_id))
    return ordered[:limit]


def apply_rank(registry, args):
    """Emit RANK positional lines followed by the count footer."""
    pairs = parse_pairs(args, {"k"})
    limit = 5
    if "k" in pairs:
        limit = parse_int(pairs["k"], 1, 100)
    lines = []
    for position, doc in enumerate(rank_documents(registry, limit), start=1):
        lines.append("RANK %d id=%s score=%d" % (position, doc.doc_id, score(doc)))
    return lines + ["OK rank count=%d" % len(lines)]
