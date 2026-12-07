"""Song entities, enumerations and lyric parsing invariants."""
from lexer import LexError, text_arg, int_arg, allowed_arg

GENRES = ("pop", "rock", "folk", "rap", "jazz")
THEMES = ("love", "loss", "hope", "city", "nature", "time")
MAX_LINES = 20
MAX_WORDS_PER_LINE = 12
MAX_LYRIC_CHARS = 420


class Song:
    """A registered lyric record."""
    __slots__ = ("sid", "title", "artist", "genre", "theme", "bpm", "lines")

    def __init__(self, sid, title, artist, genre, theme, bpm, lines):
        self.sid = sid
        self.title = title
        self.artist = artist
        self.genre = genre
        self.theme = theme
        self.bpm = bpm
        self.lines = lines

    def clone(self):
        """Deep-copy lyric lines while keeping scalar fields immutable."""
        return Song(self.sid, self.title, self.artist, self.genre,
                    self.theme, self.bpm, [list(line) for line in self.lines])

    def words(self):
        """Flatten lyric lines into a word sequence."""
        return [word for line in self.lines for word in line]


def parse_lyrics(raw):
    """Decode slash-separated lines and plus-separated lower-case words."""
    if not raw or len(raw) > MAX_LYRIC_CHARS:
        raise LexError("ARG")
    raw_lines = raw.split("/")
    if not raw_lines or len(raw_lines) > MAX_LINES:
        raise LexError("ARG")
    result = []
    for raw_line in raw_lines:
        if not raw_line:
            raise LexError("ARG")
        raw_words = raw_line.split("+")
        if len(raw_words) > MAX_WORDS_PER_LINE:
            raise LexError("ARG")
        words = []
        for raw_word in raw_words:
            word = raw_word.lower()
            if len(word) > 16 or len(word) == 0:
                raise LexError("ARG")
            for ch in word:
                if not (ch.isascii() and (ch.isalpha() or ch == "'")):
                    raise LexError("ARG")
            words.append(word)
        result.append(words)
    return result


def build_song(fields, base=None):
    """Create or update a song from validated command fields."""
    if base is None:
        sid = text_arg(fields, "id", limit=20)
        title = text_arg(fields, "title")
        artist = text_arg(fields, "artist")
        genre = allowed_arg(fields, "genre", GENRES)
        bpm = int_arg(fields, "bpm", 40, 220)
        theme = allowed_arg(fields, "theme", THEMES)
        lines = parse_lyrics(fields.get("lyrics", ""))
    else:
        sid = base.sid
        title = base.title if "title" not in fields else text_arg(fields, "title")
        artist = base.artist if "artist" not in fields else text_arg(fields, "artist")
        genre = base.genre if "genre" not in fields else allowed_arg(fields, "genre", GENRES)
        bpm = base.bpm if "bpm" not in fields else int_arg(fields, "bpm", 40, 220)
        theme = base.theme if "theme" not in fields else allowed_arg(fields, "theme", THEMES)
        lines = base.lines if "lyrics" not in fields else parse_lyrics(fields["lyrics"])
    return Song(sid, title, artist, genre, theme, bpm, lines)
