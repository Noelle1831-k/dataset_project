"""Line tokenizer and typed field decoders for the sales engine."""

MAX_ID_LEN = 16
MAX_AMOUNT = 9999999
MAX_UNITS = 9999

class LexError(Exception):
    """Raised when a line cannot be decoded into a legal request."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return [t for t in line.strip().split() if t != ""]


def split_command(tokens):
    """Return the normalized command verb plus the remaining argument tokens."""
    if not tokens:
        raise LexError("ERR SYNTAX", "empty")
    verb = tokens[0].upper()
    if not (verb.isascii() and verb.isalpha()):
        raise LexError("ERR SYNTAX", "verb")
    return verb, tokens[1:]


def _is_key(token):
    """A key is a non-empty lowercase identifier ending with '='."""
    if not token.endswith("="):
        return False
    body = token[:-1]
    if not body:
        return False
    return all(("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_" for ch in body)


def parse_fields(arg_tokens):
    """Decode `key=value` pairs; duplicate or unknown shaped tokens fail."""
    fields = {}
    for token in arg_tokens:
        if "=" not in token:
            raise LexError("ERR SYNTAX", "token")
        key, _, value = token.partition("=")
        if not _is_key(key + "="):
            raise LexError("ERR SYNTAX", "key")
        if key in fields:
            raise LexError("ERR BAD_ARG", "duplicate:" + key)
        if value == "":
            raise LexError("ERR BAD_ARG", "empty:" + key)
        fields[key] = value
    return fields


def require_keys(fields, required):
    """Assert that every required key is present and nothing else is."""
    for key in required:
        if key not in fields:
            raise LexError("ERR BAD_ARG", "missing:" + key)
    for key in fields:
        if key not in required:
            raise LexError("ERR BAD_ARG", "unknown:" + key)
    return fields


def decode_int(raw, low, high, name="value"):
    """Decode a bounded signed integer literal."""
    text = raw.strip()
    body = text[1:] if text.startswith("-") else text
    if not body or not (body.isascii() and body.isdigit()):
        raise LexError("ERR BAD_ARG", "int:" + name)
    if len(body) > 1 and body[0] == "0":
        raise LexError("ERR BAD_ARG", "pad:" + name)
    value = int(text)
    if value < low or value > high:
        raise LexError("ERR BAD_ARG", "range:" + name)
    return value


def decode_name(raw, name="name"):
    """Decode a bounded identifier made of letters, digits, '-' and '_'."""
    if not raw or len(raw) > MAX_ID_LEN:
        raise LexError("ERR BAD_ARG", "len:" + name)
    for ch in raw:
        if not ((ch.isascii() and ch.isalnum()) or ch in "_-"):
            raise LexError("ERR BAD_ARG", "char:" + name)
    return raw


def decode_choice(raw, allowed, name="choice"):
    """Decode an enumerated value, accepting any letter case."""
    upper = raw.upper()
    if upper not in allowed:
        raise LexError("ERR BAD_ARG", "enum:" + name)
    return upper
