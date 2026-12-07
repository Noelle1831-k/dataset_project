NOTE_NAMES = ["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"]
MAJOR_STEPS = [0, 2, 4, 5, 7, 9, 11]
MINOR_STEPS = [0, 2, 3, 5, 7, 8, 10]
STYLE_NAMES = ["THIRD", "FIFTH", "SIXTH", "OCTAVE"]
FIELD_NAMES = ["TEMPO", "LEVEL", "ROOT", "MODE"]


def tokenize(line):
    """Split a protocol line on arbitrary ASCII whitespace."""
    return line.strip().split()


def parse_int(text):
    """Parse a bounded signed decimal integer, rejecting partial numbers."""
    if not text:
        return None
    sign = 1
    start = 0
    if text[0] == "-" or text[0] == "+":
        if text[0] == "-":
            sign = -1
        start = 1
    if start == len(text):
        return None
    value = 0
    for pos in range(start, len(text)):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
    value = sign * value
    if value < -1000000 or value > 1000000:
        return None
    return value


def is_ascii_letter(ch):
    return ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def valid_id(text):
    if len(text) < 1 or len(text) > 24:
        return False
    if not is_ascii_letter(text[0]):
        return False
    for ch in text[1:]:
        if not (is_ascii_letter(ch) or is_ascii_digit(ch) or ch == "_" or ch == "-"):
            return False
    return True


def parse_root(text):
    for index in range(len(NOTE_NAMES)):
        if NOTE_NAMES[index] == text:
            return index
    return None


def parse_mode(text):
    if text == "MAJOR":
        return 0
    if text == "MINOR":
        return 1
    return None


def parse_style(text):
    for index in range(len(STYLE_NAMES)):
        if STYLE_NAMES[index] == text:
            return index
    return None


def parse_field(text):
    for index in range(len(FIELD_NAMES)):
        if FIELD_NAMES[index] == text:
            return index
    return None


def root_name(root):
    return NOTE_NAMES[root]


def mode_name(mode):
    return "MAJOR" if mode == 0 else "MINOR"


def style_name(style):
    return STYLE_NAMES[style]


def field_name(field):
    return FIELD_NAMES[field]


def scale_steps(mode):
    return MAJOR_STEPS if mode == 0 else MINOR_STEPS


def in_scale(pitch, root, mode):
    steps = scale_steps(mode)
    for step in steps:
        if (root + step) % 12 == pitch % 12:
            return True
    return False
