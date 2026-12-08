"""Snippet entity, catalogue constants and field-level validators."""

LANGS = ("c", "cpp", "go", "java", "js", "py", "rs", "sql")
SORTS = ("score", "id", "size")
ORDERS = ("asc", "desc")

SCORE_MIN, SCORE_MAX = 0, 10000
SIZE_MIN, SIZE_MAX = 1, 1000000
TAGS_MIN, TAGS_MAX, TAG_LEN_MAX = 1, 4, 12
ID_LEN_MAX = 24

TAG_SEP = ","
_LOWER = "abcdefghijklmnopqrstuvwxyz"
_DIGITS = "0123456789"
_ID_EXTRA = "_-"


def is_id(value):
    """Length and charset guard for entity keys."""
    if value is None or not (1 <= len(value) <= ID_LEN_MAX):
        return False
    for ch in value:
        if not (ch in _LOWER or ch in _DIGITS or ch in _ID_EXTRA):
            return False
    return True


def is_tag(value):
    """Length and charset guard for a single tag."""
    if value is None or not (1 <= len(value) <= TAG_LEN_MAX):
        return False
    for ch in value:
        if not (ch in _LOWER or ch in _DIGITS or ch in _ID_EXTRA):
            return False
    return True


def is_lang(value):
    """Membership test against the fixed language catalogue."""
    return value in LANGS


def is_sort(value):
    return value in SORTS


def is_order(value):
    return value in ORDERS


def canonical_tags(raw):
    """Split, validate, de-duplicate and sort a comma separated tag list."""
    if raw is None or raw == "":
        return None
    parts = raw.split(TAG_SEP)
    if not (TAGS_MIN <= len(parts) <= TAGS_MAX):
        return None
    seen = []
    for part in parts:
        if not is_tag(part):
            return None
        if part in seen:
            return None
        seen.append(part)
    seen.sort()
    return seen


def join_tags(tags):
    """Render a tag list back into canonical comma form."""
    if not tags:
        return "-"
    return TAG_SEP.join(tags)


class Snippet:
    """One catalogued snippet with a monotonically growing revision."""

    __slots__ = ("sid", "lang", "tags", "score", "size", "version")

    def __init__(self, sid, lang, tags, score, size, version=1):
        self.sid = sid
        self.lang = lang
        self.tags = tags
        self.score = score
        self.size = size
        self.version = version

    def copy(self):
        """Detached duplicate; journal snapshots never alias live state."""
        return Snippet(self.sid, self.lang, list(self.tags), self.score, self.size, self.version)

    def snapshot(self):
        """Flat tuple form stored in the journal for replay."""
        return (self.sid, self.lang, tuple(self.tags), self.score, self.size, self.version)

    def stamp(self):
        """Canonical pipe row used by FILTER output (rank is prefixed later)."""
        return "%s|%s|%d|%d|%s" % (
            self.sid,
            self.lang,
            self.score,
            self.size,
            join_tags(self.tags),
        )

    def rank_row(self):
        """Canonical pipe row used by LEADERBOARD output (rank is prefixed later)."""
        return "%s|%d|%s" % (self.sid, self.score, self.lang)


def restore(snapshot):
    """Rebuild a snippet from a journal tuple."""
    sid, lang, tags, score, size, version = snapshot
    return Snippet(sid, lang, list(tags), score, size, version)
