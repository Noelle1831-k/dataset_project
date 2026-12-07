"""Token decoding and syntax validation for the Metal Assault protocol."""
ROLES = ("ASSAULT", "RECON", "SUPPORT")
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def split_tokens(line):
    """Split a raw protocol line into clean tokens."""
    return line.strip().split()


def parse_int(token, low, high, code="RANGE"):
    """Decode a bounded base-10 integer or return an error code."""
    text = token.strip()
    if not text:
        return None, "BAD_INT"
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None, "BAD_INT"
    value = int(text, 10)
    if value < low or value > high:
        return None, code
    return value, ""


def valid_id(token):
    """Check the compact unit identifier alphabet and length."""
    return 1 <= len(token) <= 16 and all(ch in ID_CHARS for ch in token)


def parse_options(tokens, allowed):
    """Parse key=value options, rejecting duplicates and unknown keys."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            return None, "SYNTAX"
        key, value = token.split("=", 1)
        if not key or key not in allowed or key in fields or not value:
            return None, "BAD_FIELD"
        fields[key] = value
    return fields, ""


def role_value(text):
    """Normalize and validate a role token."""
    role = text.upper()
    return role if role in ROLES else None
