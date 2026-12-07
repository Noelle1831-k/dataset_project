"""Domain entities and invariant validation for SmartNews."""

from dataclasses import dataclass, replace

from lexer import CliError, as_int, as_word, ensure_keys

STATUS_LIVE = "live"
STATUS_MUTED = "muted"
STATUSES = (STATUS_LIVE, STATUS_MUTED)
ARTICLE_FIELDS = {"id", "topic", "source", "score", "quality", "freshness", "status"}
ARTICLE_REQUIRED = ("id", "topic", "source", "score", "quality", "freshness")


@dataclass(frozen=True)
class Article:
    """Immutable article record used by every indexed lookup."""

    id: str
    topic: str
    source: str
    score: int
    quality: int
    freshness: int
    status: str


@dataclass(frozen=True)
class Pref:
    """One user/topic affinity weight in the personalization profile."""

    user: str
    topic: str
    weight: int


def parse_status(value):
    """Normalize a status token or raise ARG."""
    text = value.lower()
    if text not in STATUSES:
        raise CliError("ARG")
    return text


def build_article(fields):
    """Build and validate an article from an already tokenized line."""
    ensure_keys(fields, ARTICLE_FIELDS, ARTICLE_REQUIRED)
    article_id = as_word(fields, "id")
    topic = as_word(fields, "topic")
    source = as_word(fields, "source")
    score = as_int(fields, "score", 0, 100)
    quality = as_int(fields, "quality", 0, 100)
    freshness = as_int(fields, "freshness", 0, 100)
    status = STATUS_LIVE
    if "status" in fields:
        status = parse_status(fields["status"])
    return Article(article_id, topic, source, score, quality, freshness, status)


def patch_article(article, fields):
    """Apply allowed update fields and return a fresh immutable article."""
    ensure_keys(fields, ARTICLE_FIELDS, ("id",))
    mutable = ARTICLE_FIELDS - {"id"}
    if not any(key in fields for key in mutable):
        raise CliError("ARG")
    return replace(
        article,
        topic=as_word(fields, "topic") if "topic" in fields else article.topic,
        source=as_word(fields, "source") if "source" in fields else article.source,
        score=as_int(fields, "score", 0, 100) if "score" in fields else article.score,
        quality=as_int(fields, "quality", 0, 100) if "quality" in fields else article.quality,
        freshness=as_int(fields, "freshness", 0, 100) if "freshness" in fields else article.freshness,
        status=parse_status(fields["status"]) if "status" in fields else article.status,
    )


def build_pref(fields):
    """Validate a complete preference row."""
    ensure_keys(fields, {"user", "topic", "weight"}, ("user", "topic", "weight"))
    return Pref(
        as_word(fields, "user"),
        as_word(fields, "topic"),
        as_int(fields, "weight", 0, 100),
    )


def parse_limit(fields):
    """Decode an optional recommendation limit with its default."""
    return as_int(fields, "limit", 1, 20, required=False, default=5)


def preference_key(user, topic):
    """Stable composite key for preference indexing."""
    return (user, topic)
