"""Line tokenizer plus integer, identifier and scale-pattern validation."""

NOTE_NAMES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")

ID_MIN_LEN = 1
ID_MAX_LEN = 12
INT_MAX_DIGITS = 9
PATTERN_MAX_DEGREES = 12
OFFSET_MIN = 0
OFFSET_MAX = 11
ROOT_MIN = 0
ROOT_MAX = 11
MAX_HISTORY = 64
MAX_K = 64
MIN_OCTAVES = 1
MAX_OCTAVES = 6

WHITESPACE = " \t\r\n\v\f"


def split_tokens(line):
    """Split a protocol line into whitespace separated tokens."""
    tokens = []
    current = ""
    for ch in line:
        if ch in WHITESPACE:
            if current:
                tokens.append(current)
                current = ""
        else:
            current = current + ch
    if current:
        tokens.append(current)
    return tokens


def parse_int(token):
    """Parse an optionally signed decimal integer, bounded in magnitude."""
    if not token:
        return (False, 0)
    index = 0
    sign = 1
    if token[0] == "-":
        sign = -1
        index = 1
    elif token[0] == "+":
        index = 1
    if index >= len(token):
        return (False, 0)
    if len(token) - index > INT_MAX_DIGITS:
        return (False, 0)
    value = 0
    while index < len(token):
        ch = token[index]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        index += 1
    return (True, sign * value)


def valid_id(token):
    """Identifiers start with a lowercase letter and stay short and plain."""
    if not token:
        return False
    if len(token) < ID_MIN_LEN or len(token) > ID_MAX_LEN:
        return False
    first = token[0]
    if first < "a" or first > "z":
        return False
    for index in range(1, len(token)):
        ch = token[index]
        if ch >= "a" and ch <= "z":
            continue
        if ch >= "0" and ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_offset(token):
    """Every pattern entry must parse as an in-range semitone offset."""
    ok, value = parse_int(token)
    if not ok:
        return None
    if value < OFFSET_MIN or value > OFFSET_MAX:
        return None
    return value


def parse_pattern(token):
    """Parse a comma separated ascending semitone pattern starting at zero."""
    if not token:
        return None
    parts = token.split(",")
    if len(parts) < 1 or len(parts) > PATTERN_MAX_DEGREES:
        return None
    offsets = []
    for part in parts:
        value = parse_offset(part)
        if value is None:
            return None
        offsets.append(value)
    if offsets[0] != OFFSET_MIN:
        return None
    previous = -1
    for value in offsets:
        if value <= previous:
            return None
        previous = value
    return offsets


def note_name(midi):
    """Render a MIDI number as a sharp-spelled scientific pitch name."""
    return NOTE_NAMES[midi % 12] + str(midi // 12 - 1)
