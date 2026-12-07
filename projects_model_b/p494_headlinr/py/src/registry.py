"""Indexed repository for active news articles."""
from domain import Article


class Registry:
    """Dictionary-backed store with monotonically assigned sequence numbers."""

    def __init__(self):
        self.items = {}
        self.next_seq = 1

    def add(self, article):
        article.seq = self.next_seq
        self.next_seq += 1
        self.items[article.id] = article
        return article

    def get(self, article_id):
        return self.items.get(article_id)

    def remove(self, article_id):
        return self.items.pop(article_id, None)

    def values(self):
        return list(self.items.values())

    def snapshot(self):
        """Capture a value-copy suitable for the undo journal."""
        return ([article.copy() for article in self.items.values()], self.next_seq)

    def restore(self, snapshot):
        """Replace repository contents from a prior snapshot."""
        articles, self.next_seq = snapshot
        self.items = {article.id: article.copy() for article in articles}

    def count(self):
        return len(self.items)
