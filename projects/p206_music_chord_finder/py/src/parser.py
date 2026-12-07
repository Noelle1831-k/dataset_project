"""Line tokenization and strict scalar validation helpers."""

QUALITIES = ("maj", "min", "dim", "aug", "sus4", "dom7", "min7", "maj7")


def tokenize(line):
    text = line.strip()
    if not text or text.startswith("#"):
        return []
    return text.split()


def is_identifier(token):
    if len(token) < 1 or len(token) > 16:
        return False
    for ch in token:
        if not ch.isascii():
            return False
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(token):
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or len(body) > 10:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < -2147483647 or value > 2147483647:
        return None
    return value


def in_range(value, low, high):
    return low <= value <= high


def quality_index(name):
    for index, quality in enumerate(QUALITIES):
        if quality == name:
            return index
    return -1


def parse_pitch_classes(token):
    fields = token.split(",")
    if len(fields) < 1 or len(fields) > 6:
        return None
    pitches = []
    seen = set()
    for field in fields:
        value = parse_int(field)
        if value is None or not in_range(value, 0, 11):
            return None
        if value in seen:
            return None
        seen.add(value)
        pitches.append(value)
    return pitches
