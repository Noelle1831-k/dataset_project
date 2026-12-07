"""Token and scalar parsers for the symptom analyzer protocol."""

MIN_DAY = 1
MAX_DAY = 10000
MAX_SEVERITY = 10
MAX_DURATION = 1440
MAX_SYM_LEN = 16


def parse_int(text):
    """Parse an optionally signed decimal integer without exceptions."""
    if not text:
        return None
    sign = 1
    start = 0
    if text[0] == "-":
        sign = -1
        start = 1
    elif text[0] == "+":
        start = 1
    if start == len(text):
        return None
    value = 0
    for index in range(start, len(text)):
        ch = text[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - ord("0"))
    return sign * value


def is_sym(text):
    if len(text) < 1 or len(text) > MAX_SYM_LEN:
        return False
    first = text[0]
    if first < "a" or first > "z":
        return False
    for ch in text[1:]:
        inside = ("a" <= ch <= "z") or ("0" <= ch <= "9")
        if not inside and ch != "_" and ch != "-":
            return False
    return True


def valid_day(value):
    return value is not None and MIN_DAY <= value <= MAX_DAY


def valid_severity(value):
    return value is not None and 0 <= value <= MAX_SEVERITY


def valid_duration(value):
    return value is not None and 0 <= value <= MAX_DURATION


def tokenize(line):
    """Split a raw input line, accepting arbitrary ASCII whitespace."""
    fields = []
    current = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current:
                fields.append("".join(current))
                current = []
        else:
            current.append(ch)
    if current:
        fields.append("".join(current))
    return fields
