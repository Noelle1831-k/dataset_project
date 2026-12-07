"""Token and value parsing for the profiler protocol."""

MAX_TOKEN = 64
MAX_ID = 100000
MAX_SCORE = 1000


def split_line(line):
    line = line.strip()
    if not line:
        return []
    return line.split()


def parse_int(text):
    if not text:
        return None
    if text[0] == "+":
        body = text[1:]
    elif text[0] == "-":
        body = text[1:]
    else:
        body = text
    if not body or not body.isdigit():
        return None
    value = int(text)
    return value


def parse_id(text):
    value = parse_int(text)
    if value is None or value <= 0 or value > MAX_ID:
        return None
    return value


def parse_score(text):
    if text == "_":
        return -1
    value = parse_int(text)
    if value is None or value < 0 or value > MAX_SCORE:
        return None
    return value


def validate_text(text):
    if not text:
        return None
    if len(text) > MAX_TOKEN:
        return None
    return text


def parse_command(tokens):
    if not tokens:
        return None
    cmd = tokens[0].upper()
    if cmd == "CREATE" and len(tokens) == 5:
        return cmd, tokens[1:]
    if cmd == "UPDATE" and len(tokens) == 4:
        return cmd, tokens[1:]
    if cmd == "DELETE" and len(tokens) == 2:
        return cmd, tokens[1:]
    if cmd == "UNDO" and len(tokens) == 1:
        return cmd, []
    if cmd == "QUERY" and len(tokens) == 4:
        return cmd, tokens[1:]
    if cmd == "RANK" and len(tokens) == 2:
        return cmd, tokens[1:]
    if cmd == "PROFILE" and len(tokens) == 1:
        return cmd, []
    if cmd == "QUIT" and len(tokens) == 1:
        return cmd, []
    return None


def valid_field(text):
    return text in ("name", "score", "city")
