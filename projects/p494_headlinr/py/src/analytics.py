"""Aggregate statistics and report formatting for Headlinr."""

from ranking import relevance


def mean_relevance(store):
    """Floor integer mean of relevance across all articles."""
    total = 0
    for art in store.articles.values():
        total += relevance(store, art)
    if len(store.articles) == 0:
        return 0
    return total // len(store.articles)


def max_relevance(store):
    """Largest relevance value, zero when the store is empty."""
    best = 0
    first = True
    for art in store.articles.values():
        val = relevance(store, art)
        if first:
            best = val
            first = False
        elif val > best:
            best = val
    return best


def min_relevance(store):
    """Smallest relevance value, zero when the store is empty."""
    best = 0
    first = True
    for art in store.articles.values():
        val = relevance(store, art)
        if first:
            best = val
            first = False
        elif val < best:
            best = val
    return best


def word_total(store):
    """Sum of word counts over the whole corpus."""
    total = 0
    for art in store.articles.values():
        total += art.words
    return total


def stats_block(store):
    """Build the ordered key/value statistics block."""
    rows = []
    rows.append(("total", store.size()))
    rows.append(("bookmarked", store.bookmark_count))
    rows.append(("topics", store.distinct_topics()))
    rows.append(("sources", store.distinct_sources()))
    rows.append(("mean_rel", mean_relevance(store)))
    rows.append(("max_rel", max_relevance(store)))
    return rows


def format_stats(store):
    """Render statistics rows as k=v protocol lines."""
    lines = []
    for key, value in stats_block(store):
        lines.append(key + "=" + str(value))
    return lines


def bucket_counts(store):
    """Count articles per score band; bands are fixed and ordered."""
    buckets = [0, 0, 0, 0]
    for art in store.articles.values():
        if art.score < 25:
            buckets[0] += 1
        elif art.score < 50:
            buckets[1] += 1
        elif art.score < 75:
            buckets[2] += 1
        else:
            buckets[3] += 1
    return buckets
