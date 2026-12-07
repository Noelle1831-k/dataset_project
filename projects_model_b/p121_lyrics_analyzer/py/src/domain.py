"""Song entities, vocabulary tables and entity invariants."""

GENRES = ("pop", "rock", "rap", "folk", "jazz", "electronic", "classical", "metal")
STATUS_ACTIVE = "ACTIVE"
STATUS_ARCHIVED = "ARCHIVED"
STATUSES = (STATUS_ACTIVE, STATUS_ARCHIVED)
UPDATE_FIELDS = ("title", "genre", "bpm", "status")

BPM_MIN = 20
BPM_MAX = 300

POSITIVE_WORDS = frozenset({
    "love", "joy", "light", "smile", "dream", "bright", "warm", "free", "hope",
    "sun", "gold", "shine",
})
NEGATIVE_WORDS = frozenset({
    "pain", "cry", "cold", "dark", "lost", "fear", "hate", "break", "alone", "rain",
    "shadow",
})
THEME_WORDS = (
    ("LOVE", frozenset({"love", "heart", "baby", "kiss", "stay"})),
    ("NIGHT", frozenset({"night", "dark", "shadow", "cold", "moon"})),
    ("ANTHEM", frozenset({"fire", "burn", "rise", "fight", "loud"})),
)


def is_valid_id(text):
    """Identifier: 1..16 chars of letters, digits, underscore or dash."""
    if not text or len(text) > 16:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def is_valid_title(text):
    """Title token: 1..40 printable chars, no whitespace."""
    if not text or len(text) > 40:
        return False
    for ch in text:
        if ch in " \t" or ord(ch) < 33:
            return False
    return True


def is_valid_genre(text):
    return text in GENRES


def is_valid_status(text):
    return text in STATUSES


def is_valid_bpm(value):
    return BPM_MIN <= value <= BPM_MAX


class Song:
    """Mutable song aggregate backed by plain integer counters."""

    __slots__ = (
        "sid", "title", "genre", "bpm", "status", "lines", "words", "letters",
        "freq", "pos", "neg", "rhymes", "suffix",
    )

    def __init__(self, sid, title, genre, bpm, status=STATUS_ACTIVE):
        self.sid = sid
        self.title = title
        self.genre = genre
        self.bpm = bpm
        self.status = status
        self.lines = 0
        self.words = 0
        self.letters = 0
        self.freq = {}
        self.pos = 0
        self.neg = 0
        self.rhymes = 0
        self.suffix = ""

    def copy(self):
        """Deep-enough copy used by journal snapshots."""
        clone = Song(self.sid, self.title, self.genre, self.bpm, self.status)
        clone.lines = self.lines
        clone.words = self.words
        clone.letters = self.letters
        clone.freq = dict(self.freq)
        clone.pos = self.pos
        clone.neg = self.neg
        clone.rhymes = self.rhymes
        clone.suffix = self.suffix
        return clone


def append_line(song, tokens, letters):
    """Fold one parsed lyric line into the song aggregate."""
    if not tokens:
        return False
    song.lines += 1
    song.words += len(tokens)
    song.letters += letters
    for token in tokens:
        song.freq[token] = song.freq.get(token, 0) + 1
        if token in POSITIVE_WORDS:
            song.pos += 1
        elif token in NEGATIVE_WORDS:
            song.neg += 1
    suffix = tokens[-1][-2:]
    if song.suffix != "" and suffix == song.suffix:
        song.rhymes += 1
    song.suffix = suffix
    return True
