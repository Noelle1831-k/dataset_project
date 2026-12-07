"""Line tokenizer and typed scalar decoders for the BookWorm protocol."""
import re

ID_RE = re.compile(r"[A-Za-z0-9_-]{1,64}\Z")
FIELD_KEYS = ("title", "author", "year", "genre", "keywords", "rating", "pages", "status")
SEARCH_KEYS = (
    "q", "genre", "year_min", "year_max", "rating_min", "rating_max",
    "pages_min", "pages_max", "status", "sort", "limit",
)
SORT_KEYS = ("rating_desc", "rating_asc", "year_desc", "year_asc", "title_asc", "pages_asc")


class LexError(Exception):
    """Raised when a token stream cannot be decoded."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code


def split_command(line):
    """Split a raw line into an upper-cased verb and its argument tail."""
    trimmed = line.strip()
    if not trimmed:
        raise LexError("SYNTAX", "blank")
    parts = trimmed.split(None, 1)
    verb = parts[0].upper()
    tail = parts[1] if len(parts) > 1 else ""
    return verb, tail


def split_pipe(tail):
    """Split a pipe-delimited record, rejecting empty segments."""
    if "|" not in tail:
        raise LexError("SYNTAX", "expected pipe record")
    fields = [seg.strip() for seg in tail.split("|")]
    return fields


def parse_int(text, low, high, name="value"):
    """Decode a decimal integer inside an inclusive range."""
    raw = text.strip()
    if not raw or not (raw.isdigit() or (raw[0] == "-" and raw[1:].isdigit())):
        raise LexError("BAD_ARG", name)
    value = int(raw, 10)
    if value < low or value > high:
        raise LexError("RANGE", name)
    return value


def parse_kv(token, allowed):
    """Decode one `key=value` token and validate the key against a whitelist."""
    if "=" not in token:
        raise LexError("SYNTAX", token)
    key, value = token.split("=", 1)
    key = key.strip().lower()
    value = value.strip()
    if key not in allowed:
        raise LexError("BAD_ARG", key)
    return key, value


def parse_pairs(tokens, allowed):
    """Fold a whitespace token list into a dictionary of validated pairs."""
    out = {}
    for token in tokens:
        key, value = parse_kv(token, allowed)
        if key in out:
            raise LexError("BAD_ARG", "duplicate " + key)
        out[key] = value
    return out


def valid_id(text):
    """True when the identifier satisfies the portable id grammar."""
    return bool(ID_RE.match(text.strip()))


def keyword_list(text):
    """Normalize a semicolon keyword list into sorted unique tokens."""
    if text.strip() in ("", "-"):
        return ()
    seen = []
    for chunk in text.split(";"):
        token = chunk.strip().lower()
        if token and token not in seen:
            seen.append(token)
    return tuple(seen)
