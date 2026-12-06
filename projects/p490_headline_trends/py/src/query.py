"""Predicate matching: category filters, keyword overlap and related stories."""
from ranking import score_of

PUNCT = ".,!?:;'\"()[]-"


def keywords(title):
    """Lowercased word set with punctuation stripped and short words dropped."""
    seen = set()
    for raw in title.split(" "):
        low = raw.lower()
        clean_chars = []
        for ch in low:
            if ch not in PUNCT:
                clean_chars.append(ch)
        token = "".join(clean_chars)
        if len(token) >= 3:
            seen.add(token)
    return sorted(seen)


def jaccard_bp(left, right):
    if not left or not right:
        return 0
    inter = 0
    for token in left:
        if token in right:
            inter += 1
    union = len(left) + len(right) - inter
    if union <= 0:
        return 0
    return (inter * 1000) // union


def list_articles(store, category, min_score):
    """Filtered listing ordered by score descending, then id ascending."""
    picked = []
    for article in store.articles.values():
        if category != "*" and article.category != category:
            continue
        score = score_of(article, store.clock)
        if score < min_score:
            continue
        picked.append((score, article.ident))
    picked.sort(key=lambda pair: (-pair[0], pair[1]))
    return picked


def relate(store, ident, limit):
    """Same-category articles ranked by keyword Jaccard similarity."""
    anchor = store.get(ident)
    if anchor is None:
        return []
    base = keywords(anchor.title)
    scored = []
    for other in store.articles.values():
        if other.ident == ident:
            continue
        if other.category != anchor.category:
            continue
        share = jaccard_bp(base, keywords(other.title))
        if share <= 0:
            continue
        scored.append((share, other.ident))
    scored.sort(key=lambda pair: (-pair[0], pair[1]))
    if limit < len(scored):
        return scored[:limit]
    return scored
