"""Token and scalar parsing helpers for the password line protocol."""

NAME_LIMIT = 16


def tokenize(line):
    """Split one input record into whitespace-separated tokens."""
    return line.strip().split()


def parse_int(text):
    """Parse a strict optional-sign decimal integer, returning None on error."""
    if text is None or text == "":
        return None
    start = 0
    if text[0] == "-":
        if len(text) == 1:
            return None
        start = 1
    elif text[0] == "+":
        return None
    for index in range(start, len(text)):
        if text[index] < "0" or text[index] > "9":
            return None
    value = int(text[start:])
    return -value if start == 1 else value


def valid_name(name):
    """Names are short ASCII identifiers beginning with a letter."""
    if name is None:
        return False
    if len(name) < 1 or len(name) > NAME_LIMIT:
        return False
    first = name[0]
    if not (("a" <= first <= "z") or ("A" <= first <= "Z")):
        return False
    for ch in name[1:]:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def parse_classes(text):
    """Convert a class string such as 'uld' into a four-bit mask."""
    if text is None or text == "":
        return None
    mask = 0
    for ch in text:
        if ch == "u":
            bit = 1
        elif ch == "l":
            bit = 2
        elif ch == "d":
            bit = 4
        elif ch == "s":
            bit = 8
        else:
            return None
        if (mask & bit) != 0:
            return None
        mask |= bit
    return mask


def classes_text(mask):
    """Render a class mask in canonical uppercase/lowercase/digit/symbol order."""
    result = ""
    if (mask & 1) != 0:
        result += "u"
    if (mask & 2) != 0:
        result += "l"
    if (mask & 4) != 0:
        result += "d"
    if (mask & 8) != 0:
        result += "s"
    return result


def parse_flag(text):
    """Accept only the literal flags 0 and 1."""
    if text == "0":
        return 0
    if text == "1":
        return 1
    return None


def valid_password(text):
    """Passwords are non-empty tokens of printable ASCII without spaces."""
    if text is None or len(text) < 1 or len(text) > 128:
        return False
    for ch in text:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True
