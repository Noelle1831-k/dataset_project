"""Integer statistical rollups and canonical report rendering."""
from domain import article_score


def summarize(registry):
    """Compute article, topic, source, and quality aggregates."""
    articles = registry.values()
    if not articles:
        return {"articles": 0, "topics": 0, "sources": 0, "mean": 0,
                "median": 0, "p90": 0, "words": 0, "top": "-"}
    values = sorted(article.quality for article in articles)
    count = len(values)
    mean = sum(values) // count
    if count % 2:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    rank = (90 * count + 99) // 100 - 1
    p90 = values[max(0, rank)]
    topic_counts = {}
    sources = set()
    for article in articles:
        topic_counts[article.topic] = topic_counts.get(article.topic, 0) + 1
        sources.add(article.source)
    top = min(topic_counts.items(), key=lambda pair: (-pair[1], pair[0]))[0]
    return {"articles": count, "topics": len(topic_counts), "sources": len(sources),
            "mean": mean, "median": median, "p90": p90,
            "words": sum(article.length for article in articles), "top": top}


def render_report(registry, preferences):
    """Render a single-line head plus a stable closing marker."""
    data = summarize(registry)
    top_score = 0
    for article in registry.values():
        top_score = max(top_score, article_score(article, preferences.get(article.topic, 0)))
    line = (f"REPORT articles={data['articles']} topics={data['topics']} "
            f"sources={data['sources']} mean={data['mean']} median={data['median']} "
            f"p90={data['p90']} top={data['top']} words={data['words']} "
            f"best={top_score}")
    return [line, "END REPORT"]
