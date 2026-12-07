"""Token and integer parsers shared by the music engine."""

GENRES = ["classical", "electronic", "jazz", "pop", "rock"]
COMMANDS = ["ADD", "UPDATE", "DEL", "UNDO", "PREDICT", "RANK", "STATS"]


def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if not text:
        return None
    body = text[1:] if text[0] == "-" else text
    if not body or not body.isdigit():
        return None
    value = int(body)
    return -value if text[0] == "-" else value


def in_range(value, low, high):
    return value is not None and low <= value <= high


def parse_id(text):
    value = parse_int(text)
    if not in_range(value, 1, 999999):
        return None
    return value


def parse_field(text, low, high):
    value = parse_int(text)
    if not in_range(value, low, high):
        return None
    return value


def parse_track_args(args):
    if len(args) != 6:
        return None
    track_id = parse_id(args[0])
    if track_id is None:
        return None
    fields = []
    limits = [(40, 220), (0, 100), (0, 100), (0, 100), (1000, 1200000)]
    for text, bounds in zip(args[1:], limits):
        value = parse_field(text, bounds[0], bounds[1])
        if value is None:
            return None
        fields.append(value)
    return [track_id] + fields


def parse_genre(text):
    return text if text in GENRES else None


def command_name(tokens):
    if not tokens:
        return None
    name = tokens[0].upper()
    return name if name in COMMANDS else None
