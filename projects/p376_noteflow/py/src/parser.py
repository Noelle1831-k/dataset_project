import re

ID_RE = re.compile(r"^[a-z0-9_]+$")
TITLE_RE = re.compile(r"^[A-Za-z0-9_.\-]+$")
INT_RE = re.compile(r"^-?[0-9]+$")

TEMPLATES = ("plain", "grid", "dots")
COLORS = ("red", "blue", "green", "amber", "violet")
FONTS = ("sans", "serif", "mono")
FIELDS = ("title", "template", "color", "font", "priority")


def tokenize(line):
    text = line.strip()
    if not text:
        return None
    return text.split()


def parse_int(text, low, high):
    if not INT_RE.match(text):
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def valid_id(text):
    return bool(text) and len(text) <= 24 and ID_RE.match(text) is not None


def valid_title(text):
    return bool(text) and len(text) <= 32 and TITLE_RE.match(text) is not None


def enum_index(text, values):
    for index in range(len(values)):
        if text == values[index]:
            return index
    return -1


def parse_depth(text):
    return parse_int(text, 0, 64)


def parse_mode(text):
    return parse_int(text, 0, 1)


def validate_field(field, value):
    if field == "title":
        if not valid_title(value):
            return None, "TITLE"
    elif field == "template":
        index = enum_index(value, TEMPLATES)
        if index < 0:
            return None, "TEMPLATE"
        return index, None
    elif field == "color":
        index = enum_index(value, COLORS)
        if index < 0:
            return None, "COLOR"
        return index, None
    elif field == "font":
        index = enum_index(value, FONTS)
        if index < 0:
            return None, "FONT"
        return index, None
    elif field == "priority":
        number = parse_int(value, 1, 100)
        if number is None:
            return None, "PRIORITY"
        return number, None
    else:
        return None, "FIELD"
    return value, None
