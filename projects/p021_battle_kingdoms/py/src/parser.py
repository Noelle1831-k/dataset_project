"""Line tokenizer plus strict integer and enum parsing helpers."""

INT_MIN = -2147483648
INT_MAX = 2147483647


def tokenize(line):
    parts = []
    cur = []
    for ch in line.strip():
        if ch == " " or ch == "\t":
            if cur:
                parts.append("".join(cur))
                cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def parse_int(text):
    if text is None or text == "":
        return None
    body = text[1:] if text[0] == "-" else text
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value < INT_MIN or value > INT_MAX:
        return None
    return value


def parse_enum(text, allowed):
    upper = text.upper() if text is not None else ""
    for name in allowed:
        if name == upper:
            return name
    return None


def valid_name(text):
    if text is None or text == "" or len(text) > 24:
        return False
    for ch in text:
        ok = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9")
        ok = ok or ch == "_" or ch == "-"
        if not ok:
            return False
    return True
