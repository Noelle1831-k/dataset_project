"""Relevance scoring and deterministic multi-key ranking for Headlinr."""

WORD_CAP = 400
WORD_STEP = 3
BOOKMARK_BONUS = 250
SCORE_SHIFT = 10


def effective_topic_weight(store, art):
    """Blend topic and source weights so both preferences matter."""
    tw = store.topic_weight(art.topic)
    if art.source in store.source_w:
        sw = store.source_weight(art.source)
        return (tw * 3 + sw) // 4
    return tw


def relevance(store, art):
    """Integer-only relevance score; every term is non-negative."""
    tw = effective_topic_weight(store, art)
    words = art.words
    if words > WORD_CAP:
        words = WORD_CAP
    base_term = art.score * tw * 2
    word_term = words * WORD_STEP
    mark_term = BOOKMARK_BONUS if art.bookmarked else 0
    return (base_term + word_term + mark_term) // SCORE_SHIFT


def rank_key(store, art):
    """Sort key: relevance desc, words desc, id asc (negate numeric keys)."""
    return (-relevance(store, art), -art.words, art.aid)


def top_k(store, k):
    """Select the k highest ranked articles; k larger than size returns all."""
    pool = [store.articles[aid] for aid in store.all_ids()]
    pool.sort(key=lambda a: rank_key(store, a))
    if k < len(pool):
        return pool[:k]
    return pool


def rel_of(store, aid):
    art = store.get(aid)
    if art is None:
        return None
    return relevance(store, art)


def compare_desc(first, second):
    """Return True when the first tuple sorts strictly before the second."""
    return first < second


def tie_break(a, b):
    """Explicit three-stage comparator used by callers that sort manually."""
    if a[0] != b[0]:
        return -1 if a[0] > b[0] else 1
    if a[1] != b[1]:
        return -1 if a[1] > b[1] else 1
    if a[2] != b[2]:
        return -1 if a[2] < b[2] else 1
    return 0


def sort_rows(rows):
    """Stable insertion sort over (rel, words, id) rows; deterministic."""
    out = list(rows)
    i = 1
    while i < len(out):
        cur = out[i]
        j = i - 1
        while j >= 0 and tie_break(cur, out[j]) < 0:
            out[j + 1] = out[j]
            j -= 1
        out[j + 1] = cur
        i += 1
    return out
