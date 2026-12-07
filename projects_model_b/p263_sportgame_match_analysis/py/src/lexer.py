"""Line tokenizer, typed decoders and shape validators for the CLI."""

MAX_LINE = 512
MAX_ID_LEN = 12
MAX_TOKEN_LEN = 16
INT_MAG_LIMIT = 999999

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"
WORD_CHARS = ID_CHARS


def tokenize(line):
    """Split one raw stdin line into tokens or flag a lexing error."""
    text = line.strip()
    if not text or text.startswith("#"):
        return [], None
    if len(text) > MAX_LINE:
        return [], "LINE_TOO_LONG"
    return text.split(), None


def parse_pairs(tokens):
    """Decode `key=value` tokens into a dict, rejecting duplicates."""
    pairs = {}
    for token in tokens:
        pos = token.find("=")
        if pos <= 0 or pos == len(token) - 1:
            return None, "BAD_ARG"
        key = token[:pos].lower()
        val = token[pos + 1:]
        if key in pairs:
            return None, "BAD_ARG"
        pairs[key] = val
    return pairs, None


def parse_int(text):
    """Strict signed decimal decoder; returns None on any syntax defect."""
    if not text:
        return None
    body = text
    if body[0] in "+-":
        body = body[1:]
    if not body or len(body) > 9:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(text, 10)
    if value < -INT_MAG_LIMIT or value > INT_MAG_LIMIT:
        return None
    return value


def valid_id(text):
    """Match identifiers: 1..12 alnum/_/- characters."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    return all(ch in ID_CHARS for ch in text)


def valid_word(text):
    """Sport and team words: 1..16 alnum/_/- characters."""
    if not text or len(text) > MAX_TOKEN_LEN:
        return False
    return all(ch in WORD_CHARS for ch in text)


def normalize_id(text):
    """Canonical upper-case match id."""
    return text.upper()


def normalize_word(text):
    """Canonical lower-case sport/team word."""
    return text.lower()


def command_of(tokens):
    """Upper-case command verb, or None for an empty token list."""
    if not tokens:
        return None
    return tokens[0].upper()


def reject_unknown_keys(pairs, allowed):
    """Return an error code when a key is outside the command's grammar."""
    for key in pairs:
        if key not in allowed:
            return "UNKNOWN_FIELD"
    return None
