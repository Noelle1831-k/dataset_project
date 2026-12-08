"""Line tokenizer plus strict primitive decoders for the showdown CLI."""

ID_MAX_LEN = 24
INT_DIGITS_MAX = 12


def ascii_alnum(ch):
    """True for ASCII letters and digits only (locale independent)."""
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")


def split_tokens(line):
    """Split one raw input line into whitespace-free tokens."""
    return line.split()


def valid_id(text):
    """Accept 1..24 characters drawn from [A-Za-z0-9_-]."""
    if not text or len(text) > ID_MAX_LEN:
        return False
    for ch in text:
        if not (ascii_alnum(ch) or ch == "_" or ch == "-"):
            return False
    return True


def decode_kv(tokens):
    """Decode `key=value` tokens, rejecting malformed or duplicate keys."""
    fields = {}
    for tok in tokens:
        if "=" not in tok:
            return None, "SYNTAX"
        key, _, value = tok.partition("=")
        if not valid_id(key) or value == "":
            return None, "SYNTAX"
        if key in fields:
            return None, "SYNTAX"
        fields[key] = value
    return fields, None


def decode_int(text):
    """Strict decimal decoder: optional minus, then ASCII digits only."""
    if not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or len(body) > INT_DIGITS_MAX:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def decode_range(text, low, high):
    """Decode an integer and enforce an inclusive bound pair."""
    value = decode_int(text)
    if value is None:
        return None, "TYPE"
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def require(fields, key):
    """Fetch a required raw field or report a missing argument."""
    value = fields.get(key)
    if value is None:
        return None, "ARG"
    return value, None


def reject_unknown(fields, allowed):
    """Keep the grammar closed by refusing any key outside the command set."""
    for key in fields:
        if key not in allowed:
            return "SYNTAX"
    return None
