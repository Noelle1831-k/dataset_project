"""Core entity containers and index maps for Headlinr."""

DEFAULT_WEIGHT = 5


class Article:
    """One news article record held by the engine."""

    def __init__(self, aid, topic, source, score, words, bookmarked):
        self.aid = aid
        self.topic = topic
        self.source = source
        self.score = score
        self.words = words
        self.bookmarked = bookmarked

    def clone(self):
        return Article(
            self.aid,
            self.topic,
            self.source,
            self.score,
            self.words,
            self.bookmarked,
        )


class Store:
    """Articles plus preference tables and derived counters."""

    def __init__(self):
        self.articles = {}
        self.order = []
        self.topic_w = {}
        self.source_w = {}
        self.bookmark_count = 0

    def reset(self):
        self.articles = {}
        self.order = []
        self.topic_w = {}
        self.source_w = {}
        self.bookmark_count = 0

    def has(self, aid):
        return aid in self.articles

    def get(self, aid):
        return self.articles.get(aid)

    def all_ids(self):
        return sorted(self.articles.keys())

    def size(self):
        return len(self.articles)

    def insert(self, article):
        if article.aid in self.articles:
            return False
        self.articles[article.aid] = article
        self.order.append(article.aid)
        if article.bookmarked:
            self.bookmark_count += 1
        return True

    def remove(self, aid):
        art = self.articles.get(aid)
        if art is None:
            return None
        del self.articles[aid]
        if aid in self.order:
            self.order.remove(aid)
        if art.bookmarked:
            self.bookmark_count -= 1
        return art

    def topic_weight(self, topic):
        return self.topic_w.get(topic, DEFAULT_WEIGHT)

    def source_weight(self, source):
        return self.source_w.get(source, DEFAULT_WEIGHT)

    def set_topic_weight(self, topic, weight):
        old = self.topic_w.get(topic, None)
        self.topic_w[topic] = weight
        return old

    def set_source_weight(self, source, weight):
        old = self.source_w.get(source, None)
        self.source_w[source] = weight
        return old

    def drop_topic_weight(self, topic):
        if topic not in self.topic_w:
            return None
        old = self.topic_w.pop(topic)
        return old

    def drop_source_weight(self, source):
        if source not in self.source_w:
            return None
        old = self.source_w.pop(source)
        return old

    def distinct_topics(self):
        seen = set()
        for art in self.articles.values():
            seen.add(art.topic)
        return len(seen)

    def distinct_sources(self):
        seen = set()
        for art in self.articles.values():
            seen.add(art.source)
        return len(seen)
