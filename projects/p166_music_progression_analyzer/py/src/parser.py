"""Tokenizer and primitive argument parsers for the progression CLI."""

NOTE_BASE = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}
NOTE_NAMES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")
QUALITY_NAMES = ("maj", "min", "dim", "aug", "dom7", "min7", "maj7")
MODES = ("maj", "min")


def tokenize(line):
    """Split an input line on runs of whitespace."""
    return line.split()


def parse_int(token):
    """Parse an optionally signed decimal integer, or return None."""
    if not token or len(token) > 12:
        return None
    text = token
    sign = 1
    if text[0] in "+-":
        if text[0] == "-":
            sign = -1
        text = text[1:]
    if not text:
        return None
    value = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    return sign * value


def valid_id(token):
    """Accept 1..16 ASCII word characters except the reserved keyword ALL."""
    if not token or len(token) > 16 or token == "ALL":
        return False
    for ch in token:
        if ch.isascii() and (ch.isalnum() or ch == "_"):
            continue
        return False
    return True


def parse_note(token):
    """Map a note token to a pitch class 0..11, or -1 when malformed."""
    if not token or len(token) > 2:
        return -1
    letter = token[0]
    if letter not in NOTE_BASE:
        return -1
    pc = NOTE_BASE[letter]
    if len(token) == 2:
        accidental = token[1]
        if accidental == "#":
            pc += 1
        elif accidental == "b":
            pc -= 1
        else:
            return -1
    return pc % 12


def note_name(pc):
    """Canonical sharp-spelled name for a pitch class."""
    return NOTE_NAMES[pc % 12]


def parse_chord(token):
    """Parse `note[:quality]` into (pitch_class, quality_index) or None."""
    if not token or token.count(":") > 1:
        return None
    if ":" in token:
        note, quality = token.split(":")
    else:
        note, quality = token, "maj"
    if quality not in QUALITY_NAMES:
        return None
    pc = parse_note(note)
    if pc < 0:
        return None
    return (pc, QUALITY_NAMES.index(quality))


def canonical_chord(chord):
    """Render a stored chord pair back to canonical token form."""
    return note_name(chord[0]) + ":" + QUALITY_NAMES[chord[1]]
