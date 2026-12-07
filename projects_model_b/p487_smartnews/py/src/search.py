"""Predicate filtering, multi-key ordering, and recommendation ranking."""

from domain import STATUS_LIVE, preference_key


def filter_articles(articles, criteria):
    """Apply optional predicates, then score/quality/id ordering."""
    topic = criteria.get("topic")
    source = criteria.get("source")
    status = criteria.get("status")
    minimum = criteria.get("min_score", 0)
    selected = []
    for article in articles:
        if topic is not None and article.topic != topic:
            continue
        if source is not None and article.source != source:
            continue
        if status is not None and article.status != status:
            continue
        if article.score < minimum:
            continue
        selected.append(article)
    selected.sort(key=lambda item: (-item.score, -item.quality, item.id))
    return selected


def relevance_for(article, weight):
    """Exact integer relevance formula shared by all language ports."""
    return 2 * article.score + article.quality + article.freshness + (weight * article.score) // 100


def rank_recommendations(articles, prefs, user, limit):
    """Return at most limit live, topic-matched (article, relevance) pairs."""
    weights = {}
    for pref in prefs:
        if pref.user == user:
            weights[preference_key(user, pref.topic)] = pref.weight
    ranked = []
    for article in articles:
        if article.status != STATUS_LIVE:
            continue
        weight = weights.get(preference_key(user, article.topic))
        if weight is None:
            continue
        ranked.append((article, relevance_for(article, weight)))
    ranked.sort(key=lambda pair: (-pair[1], -pair[0].quality, pair[0].id))
    return ranked[:limit]


def top_article(articles):
    """Best catalogue article by score, quality, then id."""
    if not articles:
        return None
    return min(articles, key=lambda item: (-item.score, -item.quality, item.id))


def top_topic(counts):
    """Most populated topic, breaking ties by lexical name."""
    if not counts:
        return None, 0
    name = min(counts, key=lambda key: (-counts[key], key))
    return name, counts[name]
