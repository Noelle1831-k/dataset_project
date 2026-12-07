"""Line tokenizer and validation helpers for the tempo CLI."""

MAX_ID = 16


def tokenize(line):
    tokens = line.strip().split()
    return tokens


def parse_int(token):
    if not token:
        return None
    start = 0
    if token[0] == "-":
        start = 1
    if start == len(token):
        return None
    for i in range(start, len(token)):
        if token[i] < "0" or token[i] > "9":
            return None
    value = int(token)
    if value < -2000000000 or value > 2000000000:
        return None
    return value


def valid_track_id(text):
    if text is None or len(text) < 1 or len(text) > MAX_ID:
        return False
    head = text[0]
    if not (("a" <= head <= "z") or ("A" <= head <= "Z")):
        return False
    for ch in text[1:]:
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def parse_bpm(token, low, high):
    value = parse_int(token)
    if value is None or value < low or value > high:
        return None
    return value


def parse_ms(token):
    value = parse_int(token)
    if value is None or value < 0:
        return None
    return value


def parse_span(t0_token, t1_token):
    low = parse_ms(t0_token)
    high = parse_ms(t1_token)
    if low is None or high is None:
        return None
    if low > high:
        return None
    return (low, high)


def parse_k(token):
    value = parse_int(token)
    if value is None or value < 1 or value > 1000:
        return None
    return value


def command_of(tokens):
    if not tokens:
        return None
    head = tokens[0].upper()
    if not head.isalpha():
        return None
    return head
