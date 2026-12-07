"""Line tokenizer and typed argument parsers with strict validation."""

ROOTS = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]

QUALITIES = {
    "maj": [0, 4, 7],
    "min": [0, 3, 7],
    "dom7": [0, 4, 7, 10],
    "maj7": [0, 4, 7, 11],
    "min7": [0, 3, 7, 10],
    "sus2": [0, 2, 7],
    "sus4": [0, 5, 7],
    "dim": [0, 3, 6],
    "aug": [0, 4, 8],
}


def tokenize(line):
    """Split a raw input line into stripped whitespace tokens."""
    return line.strip().split()


def parse_int(token, low, high):
    """Parse a base-10 integer inside an inclusive range, else None."""
    if token is None or token == "":
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body.isdigit():
        return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_id(token):
    """Identifiers are 1..12 ASCII letters, digits or underscores."""
    if token is None or len(token) == 0 or len(token) > 12:
        return False
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            return False
    return True


def parse_root(token):
    """Map a note name to its pitch class index, or None."""
    text = token.upper()
    for index in range(len(ROOTS)):
        if ROOTS[index] == text:
            return index
    return None


def parse_quality(token):
    """Normalise a quality token, returning None when unknown."""
    text = token.lower()
    if text not in QUALITIES:
        return None
    return text


def note_name(root, shift):
    """Sounding note name after applying the global transposition."""
    return ROOTS[(root + shift) % 12]
