"""Line tokenizer plus strict numeric and identifier decoders."""

ID_MAX_LEN = 15
MAX_TOKEN_LEN = 12


def tokenize(line):
    # Split a raw protocol line on runs of whitespace.
    return line.split()


def is_valid_id(tok):
    # Identifiers are short ASCII words shared verbatim by every port.
    if tok is None or len(tok) == 0 or len(tok) > ID_MAX_LEN:
        return False
    for ch in tok:
        if ch in "_-":
            continue
        if not ("0" <= ch <= "9" or "A" <= ch <= "Z" or "a" <= ch <= "z"):
            return False
    return True


def parse_uint(tok, low, high):
    # Strict base-10 decode; returns None on any syntax or range violation.
    if tok is None or len(tok) == 0 or len(tok) > MAX_TOKEN_LEN:
        return None
    total = 0
    for ch in tok:
        if ch < "0" or ch > "9":
            return None
        total = total * 10 + (ord(ch) - 48)
        if total > high:
            return None
    if total < low:
        return None
    return total


def upper_token(tok):
    # ASCII-only command normalisation keeps parity with the C port.
    out = []
    for ch in tok:
        if "a" <= ch <= "z":
            out.append(chr(ord(ch) - 32))
        else:
            out.append(ch)
    return "".join(out)
