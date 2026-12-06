"""Token and pitch-class parsing helpers for the music CLI."""

NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
LETTER_PITCH = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


def parse_int(token):
    """Parse a signed base-10 integer without accepting whitespace or junk."""
    if token is None or token == "":
        return None
    start = 0
    if token[0] == "-":
        start = 1
    elif token[0] == "+":
        start = 1
    if start == len(token):
        return None
    for index in range(start, len(token)):
        ch = token[index]
        if ch < "0" or ch > "9":
            return None
    value = 0
    for index in range(start, len(token)):
        value = value * 10 + (ord(token[index]) - 48)
    if token[0] == "-":
        value = -value
    return value


def parse_positive(token):
    """Return a positive identifier, or None for any malformed value."""
    value = parse_int(token)
    if value is None or value <= 0:
        return None
    return value


def parse_pitch(token):
    """Map a pitch integer or note spelling to a pitch class."""
    numeric = parse_int(token)
    if numeric is not None:
        if numeric < 0 or numeric > 11:
            return None
        return numeric
    if token is None or len(token) < 1 or len(token) > 2:
        return None
    letter = token[0].upper()
    if letter not in LETTER_PITCH:
        return None
    base = LETTER_PITCH[letter]
    if len(token) == 2:
        accidental = token[1]
        if accidental == "#":
            base += 1
        elif accidental == "b" or accidental == "B":
            base -= 1
        else:
            return None
    return base % 12


def parse_notes(tokens, minimum=1, maximum=12):
    """Parse a bounded non-empty sequence of note tokens."""
    if len(tokens) < minimum or len(tokens) > maximum:
        return None
    notes = []
    for token in tokens:
        pitch = parse_pitch(token)
        if pitch is None:
            return None
        notes.append(pitch)
    return notes


def pitch_name(pitch):
    """Format a pitch class using canonical sharp spelling."""
    if pitch < 0 or pitch > 11:
        return "?"
    return NOTE_NAMES[pitch]
