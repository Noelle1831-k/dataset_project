"""Line tokenizer and strict scalar decoders for the shooter protocol."""

MAX_LINE = 240
BLANK = "blank"


def parse_line(line):
    """Split one input line into an uppercase command and key/value map."""
    text = line.strip()
    if not text:
        return BLANK, None, {}
    if len(text) > MAX_LINE:
        return None, "SYNTAX", {}
    parts = text.split()
    command = parts[0]
    if not command.isalpha():
        return None, "SYNTAX", {}
    command = command.upper()
    fields = {}
    for part in parts[1:]:
        if part.count("=") != 1:
            return None, "SYNTAX", {}
        key, value = part.split("=")
        if not key.isalpha() or not value or key in fields:
            return None, "SYNTAX", {}
        fields[key.lower()] = value
    return command, None, fields


def decode_int(text):
    """Decode a canonical decimal integer without accepting float syntax."""
    if not isinstance(text, str) or not text:
        return None
    body = text[1:] if text.startswith("-") else text
    if not body.isdigit() or len(body) > 9:
        return None
    if text.startswith("-") and body == "0":
        return None
    return int(text)


def decode_word(text, limit=16):
    """Validate a compact identifier made of letters, digits and underscores."""
    if not isinstance(text, str) or not text or len(text) > limit:
        return None
    if not (text[0].isalpha() or text[0] == "_"):
        return None
    if not all(ch.isalnum() or ch == "_" for ch in text):
        return None
    return text


def require_keys(fields, required, optional=()):
    """Check exact key sets and return a stable argument error when wrong."""
    keys = set(fields)
    if not set(required).issubset(keys):
        return "ARG"
    if keys - set(required) - set(optional):
        return "ARG"
    return None
