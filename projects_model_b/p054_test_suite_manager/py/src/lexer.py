"""Line tokenizer and typed scalar decoders for the suite protocol."""

NAME_MAX = 16
DIGIT_LIMIT = 18


class LexError(Exception):
    """Decoding failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_words(line):
    """Split one protocol line on spaces, tabs and carriage returns."""
    words = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current:
                words.append(current)
                current = ""
        else:
            current += ch
    if current:
        words.append(current)
    return words


def is_name(token):
    """Accept short ASCII identifiers made of letters, digits, _ and -."""
    if token is None or len(token) == 0 or len(token) > NAME_MAX:
        return False
    for ch in token:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def decode_int(token, low, high):
    """Decode a strictly decimal integer inside an inclusive range."""
    if token is None or token == "":
        raise LexError("SYNTAX")
    start = 0
    negative = False
    if token[0] == "-" or token[0] == "+":
        negative = token[0] == "-"
        start = 1
    body = token[start:]
    if body == "" or len(body) > DIGIT_LIMIT:
        raise LexError("RANGE" if body else "SYNTAX")
    for ch in body:
        if ch < "0" or ch > "9":
            raise LexError("SYNTAX")
    value = -int(body) if negative else int(body)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def decode_choice(token, allowed):
    """Decode one keyword from a fixed vocabulary, case-insensitively."""
    if token is None:
        raise LexError("SYNTAX")
    upper = token.upper()
    if upper not in allowed:
        raise LexError("ARG")
    return upper


def decode_command(token):
    """Normalize a command word, rejecting punctuation-only tokens."""
    upper = token.upper()
    if not upper.isascii() or not upper.replace("_", "").isalnum():
        raise LexError("SYNTAX")
    return upper
