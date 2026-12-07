"""Line tokenizer and strict scalar decoders for the Street Racers CLI."""

MAX_TOKEN_LEN = 32


def tokenize(raw):
    """Split one input line into an uppercase command and key=value args."""
    text = raw.strip()
    if not text:
        return None, None, "BLANK"
    parts = text.split()
    command = parts[0].upper()
    if not command.isalpha():
        return None, None, "SYNTAX"
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            return None, None, "SYNTAX"
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or not value or len(key) > MAX_TOKEN_LEN or len(value) > MAX_TOKEN_LEN:
            return None, None, "SYNTAX"
        if not key.isalnum() or "_" in key and not key.replace("_", "").isalnum():
            return None, None, "SYNTAX"
        if key in args:
            return None, None, "SYNTAX"
        args[key] = value
    return command, args, None


def parse_int(text, low, high):
    """Decode a base-10 integer within inclusive bounds, or return None."""
    if text is None or not isinstance(text, str) or not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isdigit():
        return None
    if len(body) > 6:
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_name(text):
    """Accept short identifier-like names used for racer ids and crews."""
    if text is None or not text or len(text) > 20:
        return None
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return None
    return text


def decode_choice(text, choices, default=None):
    """Normalize a choice token against an explicit domain vocabulary."""
    if text is None:
        return default
    value = text.lower()
    if value not in choices:
        return None
    return value


def reject_extra(args, allowed):
    """Return True when an argument key is outside the command grammar."""
    for key in args:
        if key not in allowed:
            return True
    return False
