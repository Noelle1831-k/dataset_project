"""Indexed article and preference repository with aggregate counters."""

from lexer import CliError
from domain import preference_key


class Registry:
    """Primary in-memory store; exposes copies for deterministic snapshots."""

    def __init__(self):
        self._articles = {}
        self._prefs = {}

    def article_count(self):
        """Number of currently registered articles."""
        return len(self._articles)

    def pref_count(self):
        """Number of stored user/topic preference rows."""
        return len(self._prefs)

    def user_count(self):
        """Number of distinct users with at least one preference."""
        return len({pref.user for pref in self._prefs.values()})

    def add(self, article):
        """Index a new article, rejecting duplicate ids."""
        if article.id in self._articles:
            raise CliError("DUPLICATE")
        self._articles[article.id] = article

    def get(self, article_id):
        """Fetch one article or raise NOT_FOUND."""
        article = self._articles.get(article_id)
        if article is None:
            raise CliError("NOT_FOUND")
        return article

    def replace(self, article):
        """Replace an existing article after an update."""
        if article.id not in self._articles:
            raise CliError("NOT_FOUND")
        self._articles[article.id] = article

    def remove(self, article_id):
        """Remove an article and return the deleted value."""
        article = self.get(article_id)
        del self._articles[article_id]
        return article

    def set_pref(self, pref):
        """Insert or overwrite one user/topic affinity."""
        self._prefs[preference_key(pref.user, pref.topic)] = pref

    def get_pref(self, user, topic):
        """Return a preference weight or zero when absent."""
        pref = self._prefs.get(preference_key(user, topic))
        return pref.weight if pref is not None else 0

    def has_user(self, user):
        """Whether the profile contains any row for this user."""
        return any(pref.user == user for pref in self._prefs.values())

    def articles(self):
        """All articles in stable id order."""
        return [self._articles[key] for key in sorted(self._articles)]

    def prefs(self):
        """All preference rows in stable user/topic order."""
        return [self._prefs[key] for key in sorted(self._prefs)]

    def snapshot(self):
        """Opaque state pair used by the transaction journal."""
        return dict(self._articles), dict(self._prefs)

    def restore(self, state):
        """Replace current state with a journal snapshot."""
        articles, prefs = state
        self._articles = dict(articles)
        self._prefs = dict(prefs)

    def topic_counts(self):
        """Article counts grouped by topic."""
        counts = {}
        for article in self._articles.values():
            counts[article.topic] = counts.get(article.topic, 0) + 1
        return counts
