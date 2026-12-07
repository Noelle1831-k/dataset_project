"""Command tokenizer and strict integer conversion helpers."""


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def parse_int(text, low, high):
    """Parse a base-10 integer bounded by low and high, or return None."""
    if text is None or text == "":
        return None
    if text[0] == "+":
        text = text[1:]
    if text == "":
        return None
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        return None
    for index in range(start, len(text)):
        if text[index] < "0" or text[index] > "9":
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def parse_name(text):
    """Validate a short ASCII identifier used by the protocol."""
    if text is None or len(text) == 0 or len(text) > 24:
        return None
    for char in text:
        if not (char.isalpha() or char.isdigit() or char == "_"):
            return None
    return text


def expect_arity(tokens, count):
    """Return true when the token vector has exactly count entries."""
    return len(tokens) == count


def command_key(tokens):
    """Return the uppercase verb for a token list, or an empty string."""
    if len(tokens) == 0:
        return ""
    return tokens[0].upper()
