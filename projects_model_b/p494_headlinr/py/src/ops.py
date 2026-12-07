"""Stateful article operations with validation and undo capture."""
from domain import Article, valid_article
from lexer import is_slug, parse_int


def exact(fields, required, optional=()):
    """Require the declared argument key set exactly."""
    return set(fields) == set(required) | set(optional)


class OperationEngine:
    """Applies mutations to the registry and preference table."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.preferences = {}

    def _save(self):
        self.journal.capture(self.registry, self.preferences)

    def publish(self, fields):
        if not exact(fields, ("id", "topic", "source", "quality", "length")):
            return ["ERR ARGS"]
        article_id = fields["id"]
        topic = fields["topic"]
        source = fields["source"]
        if not (is_slug(article_id) and is_slug(topic) and is_slug(source)):
            return ["ERR VALUE"]
        quality = parse_int(fields["quality"], 0, 100)
        length = parse_int(fields["length"], 1, 100000)
        if quality is None or length is None:
            return ["ERR VALUE"]
        if self.registry.get(article_id) is not None:
            return ["ERR EXISTS"]
        article = Article(article_id, topic, source, quality, length)
        if not valid_article(article):
            return ["ERR VALUE"]
        self._save()
        self.registry.add(article)
        return [f"OK PUBLISH id={article_id} seq={article.seq}"]

    def revise(self, fields):
        allowed = {"id", "topic", "source", "quality", "length"}
        if "id" not in fields or not set(fields) <= allowed or len(fields) == 1:
            return ["ERR ARGS"]
        article_id = fields["id"]
        if not is_slug(article_id):
            return ["ERR VALUE"]
        article = self.registry.get(article_id)
        if article is None:
            return ["ERR NOT_FOUND"]
        topic = fields.get("topic", article.topic)
        source = fields.get("source", article.source)
        quality = article.quality
        length = article.length
        if "topic" in fields and not is_slug(topic):
            return ["ERR VALUE"]
        if "source" in fields and not is_slug(source):
            return ["ERR VALUE"]
        if "quality" in fields:
            quality = parse_int(fields["quality"], 0, 100)
            if quality is None:
                return ["ERR VALUE"]
        if "length" in fields:
            length = parse_int(fields["length"], 1, 100000)
            if length is None:
                return ["ERR VALUE"]
        self._save()
        article.topic, article.source = topic, source
        article.quality, article.length = quality, length
        return [f"OK REVISE id={article_id} quality={quality} length={length}"]

    def retract(self, fields):
        if not exact(fields, ("id",)):
            return ["ERR ARGS"]
        article_id = fields["id"]
        if not is_slug(article_id):
            return ["ERR VALUE"]
        if self.registry.get(article_id) is None:
            return ["ERR NOT_FOUND"]
        self._save()
        self.registry.remove(article_id)
        return [f"OK RETRACT id={article_id}"]

    def set_preference(self, fields):
        if not exact(fields, ("topic", "weight")):
            return ["ERR ARGS"]
        topic = fields["topic"]
        if not is_slug(topic):
            return ["ERR VALUE"]
        weight = parse_int(fields["weight"], 0, 100)
        if weight is None:
            return ["ERR VALUE"]
        self._save()
        self.preferences[topic] = weight
        return [f"OK PREF topic={topic} weight={weight}"]
