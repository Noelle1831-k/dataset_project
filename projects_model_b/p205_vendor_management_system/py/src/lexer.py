"""Line tokenizer and strict integer/token decoders."""

INT_LIMIT = 1000000000000
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")
ID_CHARS = NAME_CHARS | set("_-")
CELL_CHARS = ID_CHARS | set(".:@")


def split_words(line):
    """Split a raw protocol line into whitespace separated words."""
    return [w for w in line.split() if w != ""]


def valid_cell(text, max_len):
    """Return True when text is a non-empty printable protocol cell."""
    if text is None or len(text) == 0 or len(text) > max_len:
        return False
    for ch in text:
        if ch not in CELL_CHARS:
            return False
    return True


def valid_ident(text, max_len):
    """Return True when text is a valid identifier cell."""
    if text is None or len(text) == 0 or len(text) > max_len:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def decode_int(text, low, high):
    """Strict base-10 decode with explicit sign and inclusive bounds."""
    if text is None or len(text) == 0:
        return (False, 0)
    sign = 1
    body = text
    if body[0] == "-":
        sign = -1
        body = body[1:]
    elif body[0] == "+":
        body = body[1:]
    if len(body) == 0 or len(body) > 13:
        return (False, 0)
    for ch in body:
        if ch < "0" or ch > "9":
            return (False, 0)
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return (False, 0)
    value = value * sign
    if value < low or value > high:
        return (False, value)
    return (True, value)


def split_kv(word):
    """Return (key, value) for a key=value word, or None."""
    if "=" not in word:
        return None
    key, value = word.split("=", 1)
    if len(key) == 0 or len(value) == 0:
        return None
    return (key.lower(), value)


def tokenize(line):
    """Decode one protocol line into cmd, positional cells and kv map."""
    words = split_words(line)
    out = {"cmd": "", "pos": [], "kv": {}, "err": ""}
    if len(words) == 0:
        return out
    out["cmd"] = words[0].upper()
    for word in words[1:]:
        pair = split_kv(word)
        if pair is None:
            out["pos"].append(word)
            continue
        key, value = pair
        if key in out["kv"]:
            out["err"] = "SYNTAX"
            return out
        out["kv"][key] = value
    return out


def parse_bool(text):
    """Decode the two canonical boolean words."""
    low = text.lower()
    if low == "true" or low == "1":
        return (True, True)
    if low == "false" or low == "0":
        return (True, False)
    return (False, False)
