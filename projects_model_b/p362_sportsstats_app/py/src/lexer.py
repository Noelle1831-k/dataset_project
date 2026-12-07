"""Line tokenization and shared primitive validators."""


class ProtocolError(Exception):
    """A recoverable protocol fault carrying a stable error code."""

    def __init__(self, code, detail=""):
        super().__init__(code, detail)
        self.code = code
        self.detail = detail


def split_line(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_fields(tokens):
    """Return (uppercase command, lowercase-key field map)."""
    if not tokens:
        raise ProtocolError("SYNTAX", "empty")
    command = tokens[0].upper()
    fields = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise ProtocolError("SYNTAX", "token=" + token)
        key, value = token.split("=", 1)
        if not key or not value:
            raise ProtocolError("SYNTAX", "token=" + token)
        key = key.lower()
        if key in fields:
            raise ProtocolError("SYNTAX", "duplicate=" + key)
        fields[key] = value
    return command, fields


def parse_int(text, low, high, key):
    """Strict signed decimal parse followed by inclusive bounds checking."""
    if not text:
        raise ProtocolError("ARG", key + "=" + text)
    digits = text[1:] if text[0] == "-" else text
    if not digits or any(ch < "0" or ch > "9" for ch in digits):
        raise ProtocolError("ARG", key + "=" + text)
    value = int(text)
    if value < low or value > high:
        raise ProtocolError("RANGE", key + "=" + text)
    return value


def valid_ident(text, maximum=24):
    if not text or len(text) > maximum:
        return False
    for ch in text:
        if not ("a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9"):
            if ch != "_" and ch != "-":
                return False
    return True


def ident(text, key, maximum=24):
    if not valid_ident(text, maximum):
        raise ProtocolError("ARG", key + "=" + text)
    return text


def require(fields, names):
    for name in names:
        if name not in fields:
            raise ProtocolError("ARG", "missing=" + name)


def reject_unknown(fields, allowed):
    for key in fields:
        if key not in allowed:
            raise ProtocolError("SYNTAX", "key=" + key)
