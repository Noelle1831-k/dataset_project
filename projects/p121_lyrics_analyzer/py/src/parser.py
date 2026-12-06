"""Tokenizing, numeric parsing and lyric normalization helpers."""

MAX_ID = 16
MAX_TITLE = 40
MAX_WORDS = 200
MAX_SONGS = 12
MAX_HIST = 16

LINE_SEP = "/"
WORD_SEP = "_"


def split_fields(line):
    """Split one protocol line into whitespace separated fields."""
    fields = []
    for token in line.split():
        fields.append(token)
    return fields


def parse_int(text):
    """Strict signed decimal parser; returns None when malformed."""
    if text is None or text == "":
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def parse_nonneg(text):
    value = parse_int(text)
    if value is None or value < 0:
        return None
    return value


def valid_id(text):
    """Identifiers are 1..16 ASCII alnum/underscore, starting with a letter."""
    if text is None:
        return False
    if len(text) == 0 or len(text) > MAX_ID:
        return False
    if not ("a" <= text[0].lower() <= "z"):
        return False
    for ch in text:
        low = ch.lower()
        if ("a" <= low <= "z") or ("0" <= ch <= "9") or ch == "_":
            continue
        return False
    return True


def normalize_word(token):
    """Lowercase and keep only letters, digits and inner apostrophes."""
    lowered = token.lower()
    out = []
    for ch in lowered:
        if ("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "'":
            out.append(ch)
    return "".join(out)


def parse_lyrics(text):
    """Return surviving lines as lists of normalized words.

    Empty words and empty lines are dropped, mirroring the spec.
    """
    lines = []
    for raw_line in text.split(LINE_SEP):
        words = []
        for token in raw_line.split(WORD_SEP):
            word = normalize_word(token)
            if word != "":
                words.append(word)
        if len(words) > 0:
            lines.append(words)
    return lines
