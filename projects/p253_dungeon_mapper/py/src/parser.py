"""Line tokenization, integer parsing, and shared validation helpers."""


class CliError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


KIND_BY_NAME = {
    "room": 1,
    "corridor": 2,
    "trap": 3,
    "treasure": 4,
}
KIND_NAMES = ("room", "corridor", "trap", "treasure")


def split_line(line):
    stripped = line.strip()
    if stripped == "":
        return []
    return stripped.split()


def parse_int(token):
    if token is None or token == "":
        raise CliError("INT")
    pos = 0
    if token[0] == "-" or token[0] == "+":
        pos = 1
    if pos >= len(token):
        raise CliError("INT")
    while pos < len(token):
        ch = token[pos]
        if ch < "0" or ch > "9":
            raise CliError("INT")
        pos += 1
    value = int(token)
    if value < -1000000 or value > 1000000:
        raise CliError("INT")
    return value


def valid_id(token):
    if token is None or len(token) == 0 or len(token) > 12:
        return False
    first = token[0]
    if first < "a" or first > "z":
        return False
    for ch in token[1:]:
        if not (("a" <= ch <= "z") or ("0" <= ch <= "9") or ch == "_"):
            return False
    return True


def parse_kind(token):
    kind = KIND_BY_NAME.get(token)
    if kind is None:
        raise CliError("TYPE")
    return kind


def kind_name(kind):
    if kind < 1 or kind > 4:
        return "unknown"
    return KIND_NAMES[kind - 1]
