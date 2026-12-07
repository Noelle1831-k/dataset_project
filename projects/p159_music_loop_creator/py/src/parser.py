"""Line tokenizing and validation helpers for the loop engine."""

INSTRUMENTS = ("drum", "bass", "keys", "lead", "pad")
MAX_STEPS = 32
MAX_BEATS = 256


def split_line(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def parse_int(tok, lo, hi):
    """Parse a signed integer token inside an inclusive range."""
    if tok is None or tok == "":
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if body == "" or not body.isdigit():
        return None
    value = int(tok)
    if value < lo or value > hi:
        return None
    return value


def valid_id(tok):
    """Accept 1..16 alphanumeric, underscore or dash characters."""
    if len(tok) < 1 or len(tok) > 16:
        return False
    for ch in tok:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_instrument(tok):
    return tok.lower() in INSTRUMENTS


def parse_pattern(tok):
    """Return (steps, beats) for a valid pattern token, else None."""
    parts = tok.split(",")
    if len(parts) < 1 or len(parts) > MAX_STEPS:
        return None
    steps = []
    for part in parts:
        if part.count(":") != 1:
            return None
        pitch_token, beat_token = part.split(":")
        pitch = parse_int(pitch_token, 0, 127)
        beat = parse_int(beat_token, 1, 8)
        if pitch is None or beat is None:
            return None
        steps.append((pitch, beat))
    beats = sum(step[1] for step in steps)
    if beats > MAX_BEATS:
        return None
    return steps, beats


def parse_active(tok):
    return parse_int(tok, 0, 1)


def parse_field(tok):
    return tok.lower()
