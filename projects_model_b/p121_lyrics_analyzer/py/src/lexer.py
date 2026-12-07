"""Deterministic tokenizer and typed decoders for the lyrics CLI."""

MISSING_ARG = "MISSING_ARG"
BAD_ARG = "BAD_ARG"
INT_LIMIT = 100000000


def split_command(line):
    """Return (uppercased command, remainder) for a raw input line."""
    body = line.strip()
    if not body:
        return None, ""
    cut = -1
    for index, ch in enumerate(body):
        if ch in " \t":
            cut = index
            break
    if cut < 0:
        return body.upper(), ""
    return body[:cut].upper(), body[cut:].strip()


def take_pair(rest):
    """Pop the first key=value token; return (key, value, remainder)."""
    body = rest.strip()
    if not body:
        raise ValueError(MISSING_ARG)
    cut = len(body)
    for index, ch in enumerate(body):
        if ch in " \t":
            cut = index
            break
    token = body[:cut]
    remainder = body[cut:].strip()
    if "=" not in token:
        raise ValueError(BAD_ARG)
    key, value = token.split("=", 1)
    if not key or not value:
        raise ValueError(MISSING_ARG)
    return key.lower(), value, remainder


def split_pairs(rest):
    """Decode a whitespace-separated key=value bag (last duplicate wins)."""
    if not rest.strip():
        raise ValueError(MISSING_ARG)
    pairs = {}
    for token in rest.split():
        if "=" not in token:
            raise ValueError(BAD_ARG)
        key, value = token.split("=", 1)
        if not key or not value:
            raise ValueError(MISSING_ARG)
        pairs[key.lower()] = value
    return pairs


def parse_int(text):
    """Manual base-10 decoder so every language rounds identically."""
    if not text:
        raise ValueError(BAD_ARG)
    start = 0
    sign = 1
    first = text[0]
    if first == "-":
        sign = -1
        start = 1
    elif first == "+":
        start = 1
    if start >= len(text):
        raise ValueError(BAD_ARG)
    value = 0
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            raise ValueError(BAD_ARG)
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            raise ValueError(BAD_ARG)
    return sign * value


def tokenize_words(text):
    """Return (lowercased word tokens, total letter count)."""
    tokens = []
    letters = 0
    buf = []
    for ch in text:
        if ("a" <= ch <= "z") or ("A" <= ch <= "Z"):
            buf.append(ch.lower())
        elif buf:
            token = "".join(buf)
            tokens.append(token)
            letters += len(token)
            buf = []
    if buf:
        token = "".join(buf)
        tokens.append(token)
        letters += len(token)
    return tokens, letters
