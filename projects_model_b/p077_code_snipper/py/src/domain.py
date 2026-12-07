"""Snippet entities, normalized tags, and invariant validation."""

from dataclasses import dataclass, replace

from lexer import CliError, reject_unknown, require_fields

LANGUAGES = ("c", "cpp", "cs", "go", "java", "js", "php", "py", "rb", "rs", "ts")
MAX_ID = 1_000_000_000
MAX_LINES = 1_000_000
MAX_TAGS = 8
TAG_MAX = 24
TITLE_MAX = 64


@dataclass(frozen=True)
class Snippet:
    """Immutable indexed snippet record."""

    ident: int
    lang: str
    title: str
    tags: str
    lines: int
    quality: int


def normalize_tags(raw: str) -> str:
    """Validate, de-duplicate, and sort a comma-separated tag list."""
    if raw in ("", "-"):
        return ""
    pieces = raw.split(",")
    if not pieces or len(pieces) > MAX_TAGS:
        raise CliError("BAD_TAGS")
    seen = set()
    for tag in pieces:
        if not tag or len(tag) > TAG_MAX:
            raise CliError("BAD_TAGS")
        if not tag.replace("_", "").replace("-", "").isalnum():
            raise CliError("BAD_TAGS")
        if tag in seen:
            raise CliError("BAD_TAGS")
        seen.add(tag)
    return ",".join(sorted(seen))


def validate_lang(raw: str) -> str:
    """Normalize and validate a supported language identifier."""
    lang = raw.lower()
    if lang not in LANGUAGES:
        raise CliError("BAD_LANG")
    return lang


def validate_title(raw: str) -> str:
    """Accept compact identifier-like titles only."""
    if not raw or len(raw) > TITLE_MAX:
        raise CliError("BAD_ARG")
    if not all(ch.isalnum() or ch in "_.:+/-" for ch in raw):
        raise CliError("BAD_ARG")
    return raw


def build_snippet(fields, ident: int) -> Snippet:
    """Build a fully validated snippet from REGISTER fields."""
    reject_unknown(fields, ("id", "lang", "title", "tags", "lines", "quality"))
    require_fields(fields, ("lang", "title", "tags", "lines", "quality"))
    lines = int(fields["lines"]) if fields["lines"].isdigit() else -1
    quality = int(fields["quality"]) if fields["quality"].isdigit() else -1
    if lines < 0 or lines > MAX_LINES or quality < 0 or quality > 100:
        raise CliError("BAD_ARG")
    return Snippet(
        ident,
        validate_lang(fields["lang"]),
        validate_title(fields["title"]),
        normalize_tags(fields["tags"]),
        lines,
        quality,
    )


def apply_update(old: Snippet, fields) -> Snippet:
    """Apply a partial, validated UPDATE without changing the identifier."""
    allowed = ("lang", "title", "tags", "lines", "quality")
    reject_unknown(fields, allowed)
    if not fields:
        raise CliError("BAD_ARG")
    lang = validate_lang(fields["lang"]) if "lang" in fields else old.lang
    title = validate_title(fields["title"]) if "title" in fields else old.title
    tags = normalize_tags(fields["tags"]) if "tags" in fields else old.tags
    lines = old.lines
    quality = old.quality
    if "lines" in fields:
        lines = int(fields["lines"]) if fields["lines"].isdigit() else -1
    if "quality" in fields:
        quality = int(fields["quality"]) if fields["quality"].isdigit() else -1
    if lines < 0 or lines > MAX_LINES or quality < 0 or quality > 100:
        raise CliError("BAD_ARG")
    return replace(old, lang=lang, title=title, tags=tags, lines=lines, quality=quality)


def tag_list(snippet: Snippet):
    """Return canonical tag tokens for a snippet."""
    return [] if not snippet.tags else snippet.tags.split(",")
