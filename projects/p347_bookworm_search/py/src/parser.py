"""Line tokenizer and strict field validators for BookWorm Search."""

MAX_ID_LEN = 24
MAX_TEXT_LEN = 40
MAX_TAGS = 4
MAX_TAG_LEN = 16

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG_COUNT = "ERR ARG_COUNT"
ERR_BAD_ID = "ERR BAD_ID"
ERR_BAD_FIELD = "ERR BAD_FIELD"
ERR_BAD_VALUE = "ERR BAD_VALUE"
ERR_BAD_MODE = "ERR BAD_MODE"
ERR_BAD_RANGE = "ERR BAD_RANGE"
ERR_DUP_ID = "ERR DUP_ID"
ERR_NOT_FOUND = "ERR NOT_FOUND"
ERR_LIMIT = "ERR LIMIT"
ERR_EMPTY_HISTORY = "ERR EMPTY_HISTORY"


def tokenize(line):
    text = line.strip()
    if text == "":
        return None, None
    pos = 0
    while pos < len(text) and text[pos] not in " \t":
        pos += 1
    command = text[:pos].upper()
    rest = text[pos:].strip()
    return command, rest


def split_fields(rest, expected):
    if rest == "":
        return None
    fields = [piece.strip() for piece in rest.split("|")]
    if len(fields) != expected:
        return None
    return fields


def is_ascii_printable(text):
    for ch in text:
        code = ord(ch)
        if code < 32 or code > 126 or ch == "|":
            return False
    return True


def valid_id(value):
    if value == "" or len(value) > MAX_ID_LEN:
        return False
    first = value[0]
    if not (first.isalnum() and first.isascii()):
        return False
    for ch in value[1:]:
        if not ch.isascii():
            return False
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def valid_text(value):
    trimmed = value.strip()
    if len(trimmed) == 0 or len(trimmed) > MAX_TEXT_LEN:
        return False
    if not is_ascii_printable(trimmed):
        return False
    return True


OK = 0
BAD_TYPE = 1
BAD_RANGE = 2
BAD_TAG = 3


def parse_int(value, low, high):
    if value == "" or len(value) > 9:
        return BAD_TYPE, 0
    for ch in value:
        if ch < "0" or ch > "9":
            return BAD_TYPE, 0
    number = int(value)
    if number < low or number > high:
        return BAD_RANGE, 0
    return OK, number


def valid_tag(value):
    if len(value) == 0 or len(value) > MAX_TAG_LEN:
        return False
    for ch in value:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "-":
            continue
        return False
    return True


def parse_tags(value):
    if value == "-" or value == "":
        return OK, []
    pieces = value.split(",")
    if len(pieces) > MAX_TAGS:
        return BAD_TAG, []
    seen = []
    for piece in pieces:
        tag = piece.strip().lower()
        if not valid_tag(tag):
            return BAD_TAG, []
        if tag not in seen:
            seen.append(tag)
    seen.sort()
    return OK, seen


def parse_field(field, value):
    if field == "title" or field == "author":
        if not valid_text(value):
            return BAD_TYPE, ""
        return OK, value.strip()
    if field == "year":
        return parse_int(value.strip(), 1000, 2100)
    if field == "pages":
        return parse_int(value.strip(), 1, 100000)
    if field == "rating":
        return parse_int(value.strip(), 0, 10000)
    if field == "tags":
        return parse_tags(value.strip())
    return BAD_TYPE, None


def parse_query(mode, query):
    if mode not in ("title", "author", "tag", "any"):
        return False, ERR_BAD_MODE, ""
    text = query.strip().lower()
    if len(text) == 0 or len(text) > MAX_TEXT_LEN:
        return False, ERR_BAD_VALUE, ""
    if not is_ascii_printable(text):
        return False, ERR_BAD_VALUE, ""
    return True, "", text
