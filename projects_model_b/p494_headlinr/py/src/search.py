"""Predicate filtering, multi-key sorting, and top-K feed selection."""
from domain import article_score


def feed_entries(registry, preferences, topic, source, limit):
    """Return ranked (score, article) pairs after applying both filters."""
    rows = []
    for article in registry.values():
        if topic != "*" and article.topic != topic:
            continue
        if source != "*" and article.source != source:
            continue
        preference = preferences.get(article.topic, 0)
        rows.append((article_score(article, preference), article))
    rows.sort(key=lambda row: (-row[0], -row[1].quality, row[1].length, row[1].id))
    return rows[:limit]


def render_feed(registry, preferences, topic, source, limit):
    """Render a canonical FEED block for the command router."""
    rows = feed_entries(registry, preferences, topic, source, limit)
    lines = [f"FEED count={len(rows)} topic={topic} source={source}"]
    for position, (score, article) in enumerate(rows, 1):
        lines.append(
            f"RANK pos={position} id={article.id} topic={article.topic} "
            f"source={article.source} quality={article.quality} "
            f"length={article.length} score={score}"
        )
    lines.append("END FEED")
    return lines
