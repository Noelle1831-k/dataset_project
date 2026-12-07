"""Tokenization and strict value decoders for the key-finder protocol."""

MAX_ID = 32
MAX_NOTES = 64
LETTER_PC = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}


class CliError(Exception):
    """A recoverable protocol error with a canonical output line."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail

    def line(self):
        return "ERR " + self.code + ((" " + self.detail) if self.detail else "")


def _field_name(text):
    if not text:
        return False
    return all(ch.islower() or ch == "_" or ch.isdigit() for ch in text)


def tokenize_line(raw):
    """Return (command, fields) for a nonblank line, or None for blank input."""
    text = raw.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0]
    fields = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            raise CliError("SYNTAX")
        name, value = part.split("=")
        if not _field_name(name) or not value or name in fields:
            raise CliError("SYNTAX")
        fields[name] = value
    return command, fields


def require(fields, required, optional):
    """Reject unknown or missing fields."""
    allowed = set(required) | set(optional)
    if any(key not in allowed for key in fields):
        raise CliError("ARG")
    if any(key not in fields for key in required):
        raise CliError("ARG")


def decode_int(text, low, high):
    """Decode a base-10 non-negative integer inside an inclusive interval."""
    if not text or any(ch < "0" or ch > "9" for ch in text):
        raise CliError("ARG")
    value = int(text)
    if value < low or value > high:
        raise CliError("ARG")
    return value


def decode_id(text):
    """Validate and return a portable track identifier."""
    if not text or len(text) > MAX_ID:
        raise CliError("ARG")
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            raise CliError("ARG")
    return text


def decode_mode(text):
    """Normalize the only two supported diatonic modes."""
    mode = text.lower()
    if mode not in ("major", "minor"):
        raise CliError("ARG")
    return mode


def _pitch_parts(text, allow_octave):
    if not text or text[0] not in LETTER_PC:
        raise CliError("ARG")
    pos = 1
    accidental = ""
    if pos < len(text) and text[pos] in "#b":
        accidental = text[pos]
        pos += 1
    if allow_octave and pos < len(text):
        if pos != len(text) - 1 or text[pos] < "0" or text[pos] > "8":
            raise CliError("ARG")
        pos += 1
    if pos != len(text):
        raise CliError("ARG")
    pc = LETTER_PC[text[0]] + (1 if accidental == "#" else -1 if accidental == "b" else 0)
    return pc % 12


def decode_note(text):
    """Decode an absolute note token to a pitch class."""
    return _pitch_parts(text, True)


def decode_tonic(text):
    """Decode an octave-free tonic name to a pitch class."""
    return _pitch_parts(text, False)


def decode_notes(text):
    """Decode a comma-separated nonempty note sequence."""
    pieces = text.split(",")
    if not pieces or len(pieces) > MAX_NOTES or any(not p for p in pieces):
        raise CliError("ARG")
    return [decode_note(piece) for piece in pieces]
