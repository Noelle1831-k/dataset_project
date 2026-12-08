"""Token decoding and strict validation for the melody protocol."""
from dataclasses import dataclass

STYLES = ("pop", "jazz", "classical", "rock", "folk", "edm")
INSTRUMENTS = ("piano", "guitar", "violin", "flute", "synth", "drums")
PITCHES = ("C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B")


class LexError(Exception):
    """Raised when a line cannot be decoded as a command."""


@dataclass(frozen=True)
class Token:
    key: str
    value: str


def split_line(line):
    """Return the command and raw key/value tokens."""
    parts = line.strip().split()
    if not parts:
        return "", []
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    fields = []
    for raw in parts[1:]:
        if "=" not in raw:
            raise LexError("SYNTAX")
        key, value = raw.split("=", 1)
        if (not key or not key[0].isalpha() or
                not key.replace("_", "").isalnum() or not value):
            raise LexError("SYNTAX")
        fields.append(Token(key.lower(), value))
    return command, fields


def decode_fields(fields):
    """Build a dictionary while rejecting duplicate keys."""
    result = {}
    for token in fields:
        if token.key in result:
            raise LexError("SYNTAX")
        result[token.key] = token.value
    return result


def parse_int(mapping, key, required=True, default=0, low=None, high=None):
    """Decode a bounded decimal integer."""
    if key not in mapping:
        if required:
            raise LexError("SYNTAX")
        return default
    text = mapping[key]
    if text.startswith("+") or not text.isdigit():
        raise LexError("SYNTAX")
    value = int(text, 10)
    if (low is not None and value < low) or (high is not None and value > high):
        raise LexError("ARG")
    return value


def parse_id(mapping):
    """Decode a compact nonempty identifier."""
    if "id" not in mapping:
        raise LexError("SYNTAX")
    value = mapping["id"]
    if (not value or not value[0].isalpha() or
            not value.replace("_", "").isalnum() or "_" * 2 in value):
        raise LexError("SYNTAX")
    if len(value) > 24:
        raise LexError("ARG")
    return value


def note_midi(text):
    """Translate a scientific pitch name into a MIDI number."""
    if len(text) not in (2, 3) or text[0].upper() not in PITCHES:
        raise LexError("ARG")
    letter = text[0].upper()
    accidental = text[1] if len(text) == 3 else ""
    octave_text = text[2] if len(text) == 3 else text[1]
    if accidental and accidental != "#":
        raise LexError("ARG")
    if not octave_text.isdigit():
        raise LexError("ARG")
    octave = int(octave_text, 10)
    if octave < 0 or octave > 9:
        raise LexError("ARG")
    pc = PITCHES.index(letter + accidental)
    midi = (octave + 1) * 12 + pc
    if midi < 0 or midi > 127:
        raise LexError("ARG")
    return midi, letter + accidental + str(octave)
