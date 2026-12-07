"""Strict lexical and numeric parsing for the ThreatAnalyzer protocol."""

DIGITS = "0123456789"
STATUS_TABLE = {"OPEN": 0, "TRIAGED": 1, "MITIGATED": 2, "CLOSED": 3}


def tokenize(line):
    """Split one input line into whitespace-delimited tokens."""
    return line.strip().split()


def valid_id(text):
    """IDs are bounded, non-empty tokens without embedded whitespace."""
    if not text or len(text) > 63:
        return False
    for char in text:
        if char.isspace() or not char.isprintable():
            return False
    return True


def parse_int(text, minimum=None, maximum=None):
    """Accept an optional sign followed only by decimal digits, then range-check."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return None
    for char in body:
        if char not in DIGITS:
            return None
    try:
        value = int(text)
    except ValueError:
        return None
    if minimum is not None and value < minimum:
        return None
    if maximum is not None and value > maximum:
        return None
    return value


def parse_status(text):
    """Map a status word to its stable integer code, or -1 if unknown."""
    return STATUS_TABLE.get(text, -1)


def status_name(code):
    """Return the canonical output spelling for an integer status code."""
    names = ["OPEN", "TRIAGED", "MITIGATED", "CLOSED"]
    if 0 <= code < len(names):
        return names[code]
    return "OPEN"


def exact_args(tokens, count):
    """True when the command token list has exactly count operands."""
    return len(tokens) == count


def parse_sign(text):
    """Expose sign classification used by adversarial range tests."""
    if not text:
        return 0
    if text[0] == "-":
        return -1
    if text[0] == "+":
        return 1
    return 0
