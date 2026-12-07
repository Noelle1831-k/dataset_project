"""Article entity, invariant checks, and deterministic relevance scores."""
class Article:
    __slots__ = ("id", "topic", "source", "quality", "length", "seq")

    def __init__(self, article_id, topic, source, quality, length, seq=0):
        self.id = article_id
        self.topic = topic
        self.source = source
        self.quality = quality
        self.length = length
        self.seq = seq

    def copy(self):
        """Return an independent article value."""
        return Article(self.id, self.topic, self.source, self.quality, self.length, self.seq)


def valid_article(article):
    """Check all domain invariants in one place."""
    return (article.id and article.topic and article.source
            and 0 <= article.quality <= 100
            and 1 <= article.length <= 100000
            and article.seq >= 0)


def article_score(article, preference):
    """Integer-first personalized score; concise copy earns a small bonus."""
    brevity = 1000 - min(article.length, 1000)
    return preference * 1000000 + article.quality * 10000 + brevity
