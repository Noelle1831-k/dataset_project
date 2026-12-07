"""Line tokenizer and strict argument validation helpers."""

MAX_ID_LEN = 16
MAX_NAME_LEN = 16


def tokenize_line(line):
    tokens = []
    current = ""
    for ch in line:
        if ch in " \t\r\n":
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
    start = 0
    if text[0] == "-":
        start = 1
        if len(text) == 1:
            return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    return int(text)


def parse_ranged(text, low, high):
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def is_identifier(text):
    if text is None or len(text) < 1 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if (ch >= "a" and ch <= "z") or (ch >= "0" and ch <= "9") or ch == "_":
            continue
        return False
    return True


def is_name(text):
    if not is_identifier(text) or len(text) > MAX_NAME_LEN:
        return False
    if text[0] >= "0" and text[0] <= "9":
        return False
    return True


def expect_tokens(tokens, minimum, maximum):
    if len(tokens) < minimum or len(tokens) > maximum:
        return False
    return True
