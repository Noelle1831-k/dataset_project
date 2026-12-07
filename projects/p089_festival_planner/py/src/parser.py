"""Line tokenizer and strict integer/argument validation helpers."""

GENRES = ["classical", "electro", "folk", "hiphop", "jazz", "metal", "pop", "rock"]
INT32_MAX = 2147483647


def tokenize(line):
    tokens = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n" or ch == "\v":
            if current != "":
                tokens.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        tokens.append(current)
    return tokens


def parse_int(text):
    if text is None or text == "":
        return None
    index = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        index = 1
    elif text[0] == "+":
        index = 1
    if index >= len(text):
        return None
    value = 0
    while index < len(text):
        digit = text[index]
        if digit < "0" or digit > "9":
            return None
        value = value * 10 + (ord(digit) - 48)
        if value > INT32_MAX:
            return None
        index += 1
    return sign * value


def valid_id(text):
    if text is None or len(text) == 0 or len(text) > 31:
        return False
    for ch in text:
        if not (ch.isalpha() or ch.isdigit() or ch == "_" or ch == "-"):
            return False
    return True


def valid_genre(text):
    return text in GENRES


def parse_command(tokens):
    """Return (command, args) with an uppercased command token."""
    if len(tokens) == 0:
        return ("", [])
    return (tokens[0].upper(), tokens[1:])


def parse_header(tokens):
    """Validate arity and return the numeric argument list, or None."""
    command = tokens[0].upper()
    expected = {"INIT": 1, "BOOK": 5, "CANCEL": 1, "PRICE": 1,
                "STEP": 1, "UNDO": 0, "LIST": 1, "TOP": 1}
    if command not in expected:
        return None
    if len(tokens) - 1 != expected[command]:
        return None
    return tokens[1:]
