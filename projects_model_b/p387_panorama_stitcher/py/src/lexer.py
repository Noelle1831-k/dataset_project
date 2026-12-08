"""Strict line tokenizer and scalar decoders for the stitcher CLI."""

MAX_TOKEN = 16
INT_MIN = -(1 << 63)
INT_MAX = (1 << 63) - 1


def split_tokens(line):
    """Split a command line on spaces and tabs, dropping empty tokens."""
    return [part for part in line.replace("\t", " ").split(" ") if part != ""]


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_key(text):
    """Keys are short identifiers beginning with a letter."""
    if len(text) < 1 or len(text) > MAX_TOKEN:
        return False
    if not is_alpha(text[0]):
        return False
    for ch in text[1:]:
        if not (is_alpha(ch) or is_digit(ch) or ch == "_"):
            return False
    return True


def valid_tag(text):
    """Entity labels allow letters, digits, underscore and dash."""
    if len(text) < 1 or len(text) > MAX_TOKEN:
        return False
    if not (is_alpha(text[0]) or is_digit(text[0])):
        return False
    for ch in text[1:]:
        if not (is_alpha(ch) or is_digit(ch) or ch == "_" or ch == "-"):
            return False
    return True


def parse_int(text):
    """Decode a strict base-10 signed integer without overflow."""
    if text is None or text == "":
        return False, 0
    body = text[1:] if text[0] in "+-" else text
    if body == "":
        return False, 0
    for ch in body:
        if not is_digit(ch):
            return False, 0
    try:
        value = int(text, 10)
    except ValueError:
        return False, 0
    if value < INT_MIN or value > INT_MAX:
        return False, 0
    return True, value


def take_int(args, key, required, default):
    """Read an integer argument, returning `(error_code, value)`."""
    if key not in args:
        if required:
            return "ARG", default
        return None, default
    ok, value = parse_int(args[key])
    if not ok:
        return "SYNTAX", default
    return None, value


def split_list(text):
    """Split a comma separated identifier list into trimmed members."""
    return [part for part in text.split(",") if part != ""]


def parse_line(line):
    """Return `(error, command, args)` for one raw input line."""
    tokens = split_tokens(line)
    if not tokens:
        return "SYNTAX", "", {}
    command = tokens[0].upper()
    if len(command) < 1 or len(command) > MAX_TOKEN:
        return "SYNTAX", "", {}
    for ch in command:
        if not (is_alpha(ch) or ch == "_"):
            return "SYNTAX", "", {}
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return "SYNTAX", command, {}
        key, value = token.split("=")
        key = key.lower()
        if not valid_key(key):
            return "SYNTAX", command, {}
        if key in args:
            return "ARG", command, {}
        args[key] = value
    return None, command, args
