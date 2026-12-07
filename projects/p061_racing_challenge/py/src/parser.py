"""Line tokenizer plus strict identifier, integer and catalog validators."""

TRACKS = ("city", "desert", "alpine", "coast")
VEHICLES = ("bolt", "comet", "titan", "viper")


def tokenize(line):
    # Whitespace is collapsed so the protocol tolerates ragged stdin.
    tokens = []
    for raw in line.strip().split():
        if len(raw) > 0:
            tokens.append(raw)
    return tokens


def parse_int(text, low, high):
    # Manual scan keeps parity with C/C++ and never throws on junk input.
    if text is None or len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "+" or body[0] == "-":
        if body[0] == "-":
            sign = -1
        body = body[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_id(text, limit):
    if text is None or len(text) == 0 or len(text) > limit:
        return None
    for ch in text:
        letter = "a" <= ch <= "z" or "A" <= ch <= "Z"
        digit = "0" <= ch <= "9"
        if not (letter or digit or ch == "_"):
            return None
    return text


def parse_track(text):
    for name in TRACKS:
        if name == text:
            return name
    return None


def parse_vehicle(text):
    for name in VEHICLES:
        if name == text:
            return name
    return None


def command_of(tokens):
    if len(tokens) == 0:
        return None
    return tokens[0]
