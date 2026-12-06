"""Line tokenizer plus validation helpers for the CodeSnipper protocol."""

LANGS = ("py", "js", "cpp", "c", "go", "rs", "java", "sh")
MAX_ID_LEN = 16
MAX_TAGS = 8
MAX_TAG_LEN = 12
MAX_BODY_LINES = 40
MAX_BODY_CHARS = 400
MAX_TITLE_LEN = 32


def tokenize(line):
    """Split a raw input line on runs of whitespace."""
    return line.split()


def take_fields(line, count):
    """Split off the first `count` tokens; the remainder is free-text."""
    text = line
    parts = []
    idx = 0
    size = len(text)
    while len(parts) < count:
        while idx < size and text[idx].isspace():
            idx += 1
        if idx >= size:
            break
        start = idx
        while idx < size and not text[idx].isspace():
            idx += 1
        parts.append(text[start:idx])
    rest = text[idx:].strip()
    return parts, rest


def parse_int(text, low, high):
    """Parse a strict decimal integer inside the inclusive bounds."""
    if text is None:
        return None
    body = text.strip()
    if not body:
        return None
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        return None
    if not body.isdigit() or len(body) > 9:
        return None
    value = int(body)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    if not text or len(text) > MAX_ID_LEN:
        return False
    first = text[0]
    if not (first.isascii() and first.islower()):
        return False
    for ch in text[1:]:
        if not (ch.isascii() and (ch.islower() or ch.isdigit() or ch in "-_")):
            return False
    return True


def valid_lang(text):
    return text in LANGS


def parse_tags(text):
    """Decode a tag field; returns a list or None when malformed."""
    if text == "-":
        return []
    if not text:
        return None
    raw = text.split(",")
    if len(raw) > MAX_TAGS:
        return None
    seen = []
    for item in raw:
        if not item or len(item) > MAX_TAG_LEN:
            return None
        for ch in item:
            if not (ch.isascii() and (ch.islower() or ch.isdigit() or ch in "-_")):
                return None
        if item in seen:
            return None
        seen.append(item)
    return seen


def valid_title(text):
    """Title tokens are single words; `_` renders as a space."""
    if not text or len(text) > MAX_TITLE_LEN:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def render_title(text):
    return text.replace("_", " ")


def decode_body(text):
    """Split the `~`-escaped free-text body into real source lines."""
    if not text or len(text) > MAX_BODY_CHARS:
        return None
    lines = text.split("~")
    if len(lines) < 1 or len(lines) > MAX_BODY_LINES:
        return None
    for line in lines:
        if len(line) > 120:
            return None
        for ch in line:
            if (ord(ch) < 32 and ch != "\t") or ord(ch) > 126:
                return None
    return lines


def encode_body(lines):
    return "~".join(lines)
