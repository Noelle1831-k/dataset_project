"""Line tokenizing and field validation helpers for the document CLI."""

ERR_SYNTAX = "SYNTAX"
ERR_ID = "ID"
ERR_TYPE = "TYPE"
ERR_ARG = "ARG"
ERR_DUP = "DUP"
ERR_NOENT = "NOENT"
ERR_LIMIT = "LIMIT"
ERR_STATE = "STATE"

DOC_TYPES = ("LETTER", "MEMO", "REPORT", "SLIDES")
BLOCK_KINDS = ("TEXT", "TABLE", "IMAGE")
LAYOUT_STYLES = ("COMPACT", "NORMAL", "WIDE")


def split_line(line):
    """Split one stdin line into whitespace separated tokens."""
    tokens = line.split()
    if not tokens:
        return None
    return tokens


def is_plain_int(text, low, high):
    """Parse an unsigned decimal integer inside the inclusive range."""
    if text is None or text == "":
        return None
    if len(text) > 5:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def is_valid_id(text):
    """Document and section identifiers are short alphanumeric labels."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")):
            if ch != "_" and ch != "-":
                return False
    return True


def is_valid_title(text):
    """Titles are printable single tokens without embedded whitespace."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > 24:
        return False
    for ch in text:
        if ch.isspace():
            return False
        if ord(ch) < 33 or ord(ch) > 126:
            return False
    return True


def is_valid_type(text):
    return text in DOC_TYPES


def is_valid_kind(text):
    return text in BLOCK_KINDS


def is_valid_style(text):
    return text in LAYOUT_STYLES


def known_type_index(text):
    """Return the ordinal of a document type or -1 when unknown."""
    for i in range(len(DOC_TYPES)):
        if DOC_TYPES[i] == text:
            return i
    return -1


def parse_command(tokens):
    """Validate the leading verb and report whether it needs arguments."""
    if tokens is None:
        return None
    verb = tokens[0]
    if verb not in ("DOC", "ADD", "EDIT", "DEL", "LAYOUT", "PAGE", "RANK", "STATS", "UNDO"):
        return None
    return verb
