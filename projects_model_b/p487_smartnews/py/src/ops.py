"""Stateful SmartNews operations, policy guards, and response lines."""

from lexer import CliError, as_int, as_word, ensure_keys
from domain import (ARTICLE_FIELDS, build_article, build_pref, parse_limit,
                    patch_article, parse_status)
from journal import JournalLog
from metrics import format_article, report_lines
from registry import Registry
from search import filter_articles, rank_recommendations


class OperationEngine:
    """Coordinates registry mutations, personalization, and rollback."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, fields):
        """Create an article transactionally."""
        article = build_article(fields)
        if article.id in {item.id for item in self.registry.articles()}:
            raise CliError("DUPLICATE")
        self.journal.capture(self.registry)
        self.registry.add(article)
        return [f"OK REGISTER id={article.id} articles={self.registry.article_count()}"]

    def update(self, fields):
        """Patch mutable article fields and record the prior state."""
        ensure_keys(fields, ARTICLE_FIELDS, ("id",))
        article = self.registry.get(as_word(fields, "id"))
        patched = patch_article(article, fields)
        self.journal.capture(self.registry)
        self.registry.replace(patched)
        return [f"OK UPDATE id={patched.id}"]

    def remove(self, fields):
        """Delete an article transactionally."""
        ensure_keys(fields, {"id"}, ("id",))
        article = self.registry.get(as_word(fields, "id"))
        self.journal.capture(self.registry)
        self.registry.remove(article.id)
        return [f"OK REMOVE id={article.id} articles={self.registry.article_count()}"]

    def pref(self, fields):
        """Set one user/topic weight, replacing an earlier value."""
        pref = build_pref(fields)
        self.journal.capture(self.registry)
        self.registry.set_pref(pref)
        return [f"OK PREF user={pref.user} topic={pref.topic} weight={pref.weight}"]

    def recommend(self, fields):
        """Rank live topic-matched articles for a known user."""
        ensure_keys(fields, {"user", "limit"}, ("user",))
        user = as_word(fields, "user")
        if not self.registry.has_user(user):
            raise CliError("EMPTY")
        limit = parse_limit(fields)
        ranked = rank_recommendations(
            self.registry.articles(), self.registry.prefs(), user, limit
        )
        lines = [f"RECOMMEND count={len(ranked)}"]
        for index, (article, relevance) in enumerate(ranked, start=1):
            lines.append(f"RANK rank={index} id={article.id} relevance={relevance}")
        return lines

    def filter(self, fields):
        """Filter and deterministically sort the article catalogue."""
        ensure_keys(fields, {"topic", "source", "status", "min_score"}, ())
        criteria = {
            "topic": as_word(fields, "topic", required=False),
            "source": as_word(fields, "source", required=False),
            "status": parse_status(fields["status"]) if "status" in fields else None,
            "min_score": as_int(fields, "min_score", 0, 100, required=False, default=0),
        }
        rows = filter_articles(self.registry.articles(), criteria)
        lines = [f"FILTER count={len(rows)}"]
        for article in rows:
            lines.append(
                f"ITEM id={article.id} topic={article.topic} source={article.source} "
                f"score={article.score} quality={article.quality} "
                f"freshness={article.freshness} status={article.status}"
            )
        return lines

    def inspect(self, fields):
        """Return complete fields for one article."""
        ensure_keys(fields, {"id"}, ("id",))
        article = self.registry.get(as_word(fields, "id"))
        return [format_article(article)]

    def report(self, fields):
        """Emit integer quality rollups and catalogue leaders."""
        ensure_keys(fields, set(), ())
        return report_lines(self.registry)

    def rollback(self, fields):
        """Replay up to n recorded snapshots, defaulting to one."""
        ensure_keys(fields, {"n"}, ())
        requested = as_int(fields, "n", 1, 64, required=False, default=1)
        state, restored = self.journal.rollback(requested)
        self.registry.restore(state)
        return [
            f"OK ROLLBACK restored={restored} remaining={self.journal.size()} "
            f"articles={self.registry.article_count()} prefs={self.registry.pref_count()}"
        ]
