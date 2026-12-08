"""Line tokenizer and strict scalar decoder for the score keeper protocol."""

TEAM_MIN_LEN = 1
TEAM_MAX_LEN = 16
INT_MAX_DIGITS = 12


def is_team_token(text):
    """Return True for a safe, bounded team identifier."""
    if len(text) < TEAM_MIN_LEN or len(text) > TEAM_MAX_LEN:
        return False
    if not text[0].isalnum():
        return False
    for char in text:
        if not (char.isalnum() or char == "_" or char == "-"):
            return False
    return True


def parse_int(text, low, high):
    """Decode a bounded signed decimal integer, or return None."""
    if text is None or text == "":
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if body == "" or len(body) > INT_MAX_DIGITS:
        return None
    if not body.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def tokenize(line):
    """Split one line into an uppercase command and a key/value dictionary."""
    parts = line.strip().split()
    if not parts:
        return "", {}, None
    command = parts[0].upper()
    if not command.isalpha():
        return "", {}, "SYNTAX"
    args = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            return "", {}, "SYNTAX"
        key, value = part.split("=", 1)
        key = key.lower()
        key_body = key.replace("_", "")
        if not key or not key_body.isalpha() or value == "":
            return "", {}, "SYNTAX"
        if key in args:
            return "", {}, "SYNTAX"
        args[key] = value
    return command, args, None
