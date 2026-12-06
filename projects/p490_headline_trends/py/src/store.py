"""Article container, clock and insertion/removal primitives."""


class Article:
    __slots__ = ("ident", "category", "sentiment", "views", "reactions",
                 "title", "created_at")

    def __init__(self, ident, category, sentiment, views, title, created_at):
        self.ident = ident
        self.category = category
        self.sentiment = sentiment
        self.views = views
        self.reactions = 0
        self.title = title
        self.created_at = created_at

    def clone(self):
        copy = Article(self.ident, self.category, self.sentiment,
                       self.views, self.title, self.created_at)
        copy.reactions = self.reactions
        return copy


class Store:
    def __init__(self):
        self.articles = {}
        self.clock = 0

    def tick(self):
        self.clock += 1
        return self.clock

    def get(self, ident):
        return self.articles.get(ident)

    def has(self, ident):
        return ident in self.articles

    def insert(self, article):
        self.articles[article.ident] = article

    def remove(self, ident):
        if ident in self.articles:
            del self.articles[ident]
            return True
        return False

    def size(self):
        return len(self.articles)
