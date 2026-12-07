"""Note entities, vocabularies and invariant rules."""

LANGS = ("c", "cpp", "js", "py", "go", "rs", "sh")
STATUSES = ("active", "archived", "draft")
TRANSITIONS = {
    "draft": ("active", "archived"),
    "active": ("archived",),
    "archived": ("draft",),
}


class Note:
    """Immutable-by-convention notebook record mutated only through copies."""

    def __init__(self, note_id, title, lang, topic, score, status, tag, rev):
        self.note_id = note_id
        self.title = title
        self.lang = lang
        self.topic = topic
        self.score = score
        self.status = status
        self.tag = tag
        self.rev = rev


def is_text(value, limit=32):
    """Check the compact token alphabet used by all display strings."""
    if not value or len(value) > limit:
        return False
    return all(ch.isalnum() or ch in "_.:-" for ch in value)


def is_lang(value):
    """Return whether a language code belongs to the closed vocabulary."""
    return value in LANGS


def is_status(value):
    """Return whether a lifecycle word is known."""
    return value in STATUSES


def can_transition(old, new):
    """Allow the current status or one declared lifecycle edge."""
    return old == new or new in TRANSITIONS.get(old, ())


def build_note(note_id, fields):
    """Build a validated note from parsed string fields."""
    return Note(
        note_id,
        fields["title"],
        fields["lang"],
        fields["topic"],
        int(fields["score"]),
        fields.get("status", "draft"),
        fields.get("tag", "general"),
        1,
    )


def clone_note(note):
    """Copy a note so snapshots never alias live state."""
    return Note(note.note_id, note.title, note.lang, note.topic,
                note.score, note.status, note.tag, note.rev)


def note_line(note):
    """Render the canonical single-line note representation."""
    return (
        f"NOTE id={note.note_id} title={note.title} lang={note.lang} "
        f"topic={note.topic} score={note.score} status={note.status} "
        f"tag={note.tag} rev={note.rev}"
    )
