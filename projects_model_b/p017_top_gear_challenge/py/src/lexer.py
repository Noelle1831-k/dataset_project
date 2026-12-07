"""Line tokenizer and typed field decoders for the Top Gear Challenge CLI."""

MAX_FIELDS = 16
MAX_LINE_LEN = 4096


class SyntaxFault(Exception):
    """Carries the ERR code that the router must print."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def _is_alpha(text):
    if not text:
        return False
    for ch in text:
        if not (("A" <= ch <= "Z") or ("a" <= ch <= "z")):
            return False
    return True


def _is_digits(text):
    if not text:
        return False
    for ch in text:
        if not ("0" <= ch <= "9"):
            return False
    return True


def tokenize(line):
    if len(line) > MAX_LINE_LEN:
        raise SyntaxFault("SYNTAX")
    stripped = line.strip()
    if not stripped or stripped[0] == "#":
        return []
    tokens = stripped.split()
    if len(tokens) > MAX_FIELDS:
        raise SyntaxFault("SYNTAX")
    return tokens


def command_of(tokens):
    head = tokens[0].upper()
    if not _is_alpha(head) or len(head) > 12:
        raise SyntaxFault("SYNTAX")
    return head


def field_map(tokens):
    fields = {}
    for token in tokens[1:]:
        key, sep, value = token.partition("=")
        if not sep or not key or not value:
            raise SyntaxFault("SYNTAX")
        key = key.lower()
        if not _is_alpha(key) or key in fields:
            raise SyntaxFault("SYNTAX")
        fields[key] = value
    return fields


def require_keys(fields, keys):
    for key in keys:
        if key not in fields:
            raise SyntaxFault("ARG")


def reject_unknown(fields, allowed):
    for key in fields:
        if key not in allowed:
            raise SyntaxFault("SYNTAX")


def decode_int(fields, key, low, high, default=None):
    if key not in fields:
        if default is None:
            raise SyntaxFault("ARG")
        return default
    raw = fields[key]
    body = raw[1:] if raw[:1] in ("+", "-") else raw
    if not _is_digits(body):
        raise SyntaxFault("ARG")
    value = int(raw, 10)
    if value < low or value > high:
        raise SyntaxFault("RANGE")
    return value


def decode_word(fields, key, low, high, default=None):
    if key not in fields:
        if default is None:
            raise SyntaxFault("ARG")
        return default
    raw = fields[key].lower()
    if not _is_alpha(raw) or len(raw) < low or len(raw) > high:
        raise SyntaxFault("ARG")
    return raw


def decode_id(fields, key, low, high):
    if key not in fields:
        raise SyntaxFault("ARG")
    raw = fields[key].lower()
    if len(raw) < low or len(raw) > high:
        raise SyntaxFault("ARG")
    if not _is_alpha(raw[0]):
        raise SyntaxFault("ARG")
    for ch in raw[1:]:
        if not (_is_alpha(ch) or ("0" <= ch <= "9")):
            raise SyntaxFault("ARG")
    return raw


def decode_choice(fields, key, allowed, default):
    raw = fields.get(key)
    if raw is None:
        return default
    raw = raw.lower()
    if raw not in allowed:
        raise SyntaxFault("ARG")
    return raw
