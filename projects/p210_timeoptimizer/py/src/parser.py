"""Line tokenizer and strict unsigned-integer argument parsing."""

MAX_ID = 999999
MAX_DUR = 100000
MAX_DEADLINE = 1000000
MAX_DEPS = 32
MAX_TOKENS = 16


def tokenize(line):
    """Split a protocol line into tokens, tolerating runs of whitespace."""
    tokens = []
    for piece in line.strip().split():
        if len(tokens) >= MAX_TOKENS:
            break
        tokens.append(piece)
    return tokens


def parse_uint(text):
    """Return the value of a digits-only token, or None when it is not valid."""
    if text is None:
        return None
    if text == "":
        return None
    if len(text) > 9:
        return None
    index = 0
    while index < len(text):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        index += 1
    value = int(text)
    return value


def in_range(value, low, high):
    """Inclusive range guard that also rejects a failed parse."""
    if value is None:
        return False
    return low <= value <= high


def parse_deps(text, self_id):
    """Parse the dependency token; None means malformed, [] means no deps."""
    if text == "-":
        return []
    if text == "":
        return None
    seen = []
    for piece in text.split(","):
        if piece == "":
            return None
        dep = parse_uint(piece)
        if dep is None or not in_range(dep, 1, MAX_ID):
            return None
        if dep == self_id:
            return None
        if dep in seen:
            return None
        seen.append(dep)
        if len(seen) > MAX_DEPS:
            return None
    return seen


def format_deps(deps):
    """Render a dependency list back to its canonical token."""
    if len(deps) == 0:
        return "-"
    pieces = []
    for dep in deps:
        pieces.append(str(dep))
    return ",".join(pieces)
