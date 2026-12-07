"""Strict line tokenizer and scalar decoders for the defender console."""

def tokenize(line):
    """Split a command line and reject missing command text."""
    parts = line.strip().split()
    if not parts:
        return None, "ERR SYNTAX empty line"
    return parts, None


def decode_int(text, low, high, label):
    """Decode a bounded base-10 integer without float or reflection tricks."""
    if not text or (text[0] == '-' and len(text) == 1):
        return None, "ERR SYNTAX %s expected integer" % label
    body = text[1:] if text[0] == '-' else text
    if not body.isdigit():
        return None, "ERR SYNTAX %s expected integer" % label
    value = int(text)
    if value < low or value > high:
        return None, "ERR RANGE %s outside %d..%d" % (label, low, high)
    return value, None


def valid_name(text, limit=16):
    """Accept the compact ASCII identifier used by sectors and enemies."""
    if not text or len(text) > limit:
        return False
    for char in text:
        if not (char.isalnum() or char == "_"):
            return False
    return True


def upper_word(text, allowed):
    """Validate an uppercase keyword against a fixed command vocabulary."""
    word = text.upper()
    if word not in allowed:
        return None, "ERR SYNTAX expected " + "|".join(allowed)
    return word, None


def need(tokens, count, usage):
    """Enforce the exact arity of a command."""
    if len(tokens) != count:
        return "ERR SYNTAX " + usage
    return None
