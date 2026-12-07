"""Integer statistical rollups and canonical output formatters."""

from search import top_article, top_topic


def format_article(article):
    """Canonical one-line article representation."""
    return (
        f"ARTICLE id={article.id} topic={article.topic} source={article.source} "
        f"score={article.score} quality={article.quality} "
        f"freshness={article.freshness} status={article.status}"
    )


def quality_summary(articles):
    """Mean/median/min/max with basis-point integer arithmetic."""
    if not articles:
        return {"avg_bp": 0, "median_bp": 0, "min": 0, "max": 0}
    values = sorted(article.quality for article in articles)
    total = sum(values)
    size = len(values)
    average = (total * 100) // size
    middle = size // 2
    if size % 2 == 1:
        median = values[middle] * 100
    else:
        median = (values[middle - 1] + values[middle]) * 5000
    return {
        "avg_bp": average,
        "median_bp": median,
        "min": values[0],
        "max": values[-1],
    }


def report_lines(registry):
    """Build the deterministic catalogue report block."""
    articles = registry.articles()
    live = sum(1 for article in articles if article.status == "live")
    muted = len(articles) - live
    summary = quality_summary(articles)
    leader = top_article(articles)
    topic, topic_count = top_topic(registry.topic_counts())
    leader_id = leader.id if leader is not None else "-"
    topic_name = topic if topic is not None else "-"
    return [
        f"REPORT articles={len(articles)} live={live} muted={muted} "
        f"users={registry.user_count()} prefs={registry.pref_count()}",
        f"QUALITY avg_bp={summary['avg_bp']} median_bp={summary['median_bp']} "
        f"min={summary['min']} max={summary['max']}",
        f"TOP_ARTICLE id={leader_id}",
        f"TOPIC name={topic_name} count={topic_count}",
    ]
