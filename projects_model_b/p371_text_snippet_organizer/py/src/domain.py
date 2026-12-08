"""Entity model, tag policy and score invariants."""

from dataclasses import dataclass, field

from lexer import CommandError, TEXT_RE

MAX_RECORDS = 512
MAX_ID_LEN = 16
MAX_TITLE = 80
MAX_BODY = 80
MAX_DESC = 120
MAX_TAGS = 8
MAX_TAG_LEN = 12
ID_RE = None


def _id_chars():
    """Return the permitted characters for stable identifiers."""
    return set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


ID_CHARS = _id_chars()


def validate_id(value):
    """Accept compact ASCII identifiers of bounded length."""
    if len(value) < 1 or len(value) > MAX_ID_LEN:
        raise CommandError("ARG")
    if any(ch not in ID_CHARS for ch in value):
        raise CommandError("ARG")
    return value


def normalize_tags(raw):
    """Decode comma tags, lower-case them and impose a canonical order."""
    pieces = raw.split(",")
    if len(pieces) > MAX_TAGS:
        raise CommandError("ARG")
    tags = []
    for piece in pieces:
        tag = piece.lower()
        if len(tag) < 1 or len(tag) > MAX_TAG_LEN:
            raise CommandError("ARG")
        if any(ch not in ID_CHARS for ch in tag):
            raise CommandError("ARG")
        if tag not in tags:
            tags.append(tag)
    return sorted(tags)


def score_for(title, body, desc, tags):
    """Compute the integer utility score without floating point."""
    return 3 * len(title) + 2 * len(body) + len(desc) + 11 * len(tags)


@dataclass
class Snippet:
    """One catalog entry; tags are sorted and never duplicated."""

    id: str
    title: str
    body: str
    desc: str
    tags: list = field(default_factory=list)
    rev: int = 0
    seq: int = 0
    score: int = 0

    def refresh(self):
        """Recompute the derived score after a field replacement."""
        self.score = score_for(self.title, self.body, self.desc, self.tags)
        return self.score

    def clone(self):
        """Return an independent snapshot suitable for the undo journal."""
        return Snippet(self.id, self.title, self.body, self.desc, list(self.tags),
                       self.rev, self.seq, self.score)

    def tags_text(self):
        """Render the canonical tag list, using '-' for an empty set."""
        return ",".join(self.tags) if self.tags else "-"


def build_snippet(ident, title, body, desc, tags, seq):
    """Construct a validated snippet at revision zero."""
    validate_id(ident)
    if len(title) < 1 or len(title) > MAX_TITLE or not TEXT_RE.fullmatch(title):
        raise CommandError("ARG")
    if len(body) < 1 or len(body) > MAX_BODY or not TEXT_RE.fullmatch(body):
        raise CommandError("ARG")
    if len(desc) > MAX_DESC or not TEXT_RE.fullmatch(desc):
        raise CommandError("ARG")
    item = Snippet(ident, title, body, desc, tags, 0, seq)
    item.refresh()
    return item
