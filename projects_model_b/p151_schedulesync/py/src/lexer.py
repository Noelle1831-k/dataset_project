"""Line tokenizer and strict scalar decoders for the ScheduleSync engine."""

MAX_NUMBER = 1000000000


def split_tokens(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_pairs(tokens):
    """Decode unique key=value tokens, returning None on any syntax defect."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            return None
        pairs[key] = value
    return pairs


def parse_uint(text):
    """Decode a non-negative ASCII integer bounded by MAX_NUMBER."""
    if not text or len(text) > 12:
        return None
    for char in text:
        if char < "0" or char > "9":
            return None
    value = int(text)
    if value > MAX_NUMBER:
        return None
    return value


def valid_token(text, limit):
    """Validate a compact identifier or title token."""
    if text is None or len(text) == 0 or len(text) > limit:
        return False
    for char in text:
        if char.isalnum() or char == "_" or char == "-":
            continue
        return False
    return True


def command_args(tokens):
    """Return command and decoded pairs; command is upper-case protocol text."""
    if not tokens:
        return None, None
    pairs = parse_pairs(tokens[1:])
    if pairs is None:
        return tokens[0], None
    return tokens[0], pairs
