"""Line tokenizer and strict token validators for the NoteSync+ protocol.

Every helper is pure: it inspects one token (or a whole raw line) and returns a
normalised value or None.  No exceptions escape to the command loop.
"""


def tokenize(line):
    """Split a protocol line on spaces and tabs, dropping empty fields."""
    fields = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t":
            if current != "":
                fields.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        fields.append(current)
    return fields


def is_ascii_digits(text):
    """True when text is non-empty and contains only ASCII decimal digits."""
    if text is None or len(text) == 0:
        return False
    for ch in text: 
        if ch < "0" or ch > "9":
            return False
    return True


def parse_uint(text, limit):
    """Parse a non-negative decimal integer, capped by limit; None on failure."""
    if not is_ascii_digits(text):
        return None
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
        if value > limit:
            return None
    return value


def valid_token(text, limit):
    """Printable single token (no whitespace, ASCII 33..126), length 1..limit."""
    if text is None:
        return False
    if len(text) == 0 or len(text) > limit:
        return False
    for ch in text:
        code = ord(ch)
        if code <= 32 or code > 126:
            return False
    return True


def valid_ident(text, limit):
    """Identifier/tag token: ASCII alphanumerics plus '_' and '-'."""
    if not valid_token(text, limit):
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
        if ord(ch) > 126:
            return False
    return True


def command_of(fields):
    """Uppercase command keyword of a tokenised line, or empty string."""
    if len(fields) == 0:
        return ""
    return fields[0].upper()


def parse_command(fields):
    """Return (verb, args-tuple) with the verb uppercased and args untouched."""
    if len(fields) == 0:
        return "", ()
    return fields[0].upper(), tuple(fields[1:])
