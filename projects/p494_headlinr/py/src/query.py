"""Filtering, lookup and listing scans for Headlinr."""

from ranking import relevance


def find_by_id(store, aid):
    """Return the article or None when the identifier is unknown."""
    if not store.has(aid):
        return None
    return store.get(aid)


def filter_ids(store, topic, source):
    """Collect ids matching optional topic and source predicates."""
    hits = []
    for aid in store.all_ids():
        art = store.articles[aid]
        if topic is not None and art.topic != topic:
            continue
        if source is not None and art.source != source:
            continue
        hits.append(aid)
    return hits


def scan_range(store, low_words, high_words):
    """Collect ids whose word count falls inside an inclusive band."""
    hits = []
    for art in store.articles.values():
        if art.words < low_words:
            continue
        if art.words > high_words:
            continue
        hits.append(art.aid)
    hits.sort()
    return hits


def list_rows(store, topic, source):
    """Build (id, relevance) rows for LIST with lexicographic id order."""
    rows = []
    for aid in filter_ids(store, topic, source):
        art = store.articles[aid]
        rows.append((aid, relevance(store, art)))
    return rows


def search_topic_prefix(store, prefix):
    """Collect ids whose topic starts with the given prefix."""
    hits = []
    for aid in store.all_ids():
        art = store.articles[aid]
        if art.topic.startswith(prefix):
            hits.append(aid)
    return hits


def detail_lines(store, art):
    """Render the fixed GET block for a single article."""
    lines = []
    lines.append("id=" + art.aid)
    lines.append("topic=" + art.topic)
    lines.append("source=" + art.source)
    lines.append("score=" + str(art.score))
    lines.append("words=" + str(art.words))
    lines.append("book=" + str(art.bookmarked))
    lines.append("rel=" + str(relevance(store, art)))
    return lines


def count_bookmarked(store):
    """Count currently bookmarked articles without trusting the cached value."""
    total = 0
    for art in store.articles.values():
        if art.bookmarked:
            total += 1
    return total
