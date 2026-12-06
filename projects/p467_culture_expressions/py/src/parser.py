"""Token, identifier, and integer validation for the line protocol."""

FORMS = ("music", "dance", "art", "story")
FIELDS = ("culture", "form", "title", "duration", "rating")


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_uint(text):
    if not text:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    value = int(text)
    if value > 1000000:
        return None
    return value


def valid_token(text, limit):
    if len(text) == 0 or len(text) > limit:
        return False
    for pos, ch in enumerate(text):
        if ch.isascii() and (ch.isalnum() or ch == "_" or ch == "-"):
            if pos == 0 and not ch.isalnum():
                return False
        else:
            return False
    return True


def valid_id(text):
    return valid_token(text, 20)


def valid_name(text):
    return valid_token(text, 20)


def valid_title(text):
    return valid_token(text, 32)


def valid_form(text):
    return text in FORMS


def field_index(text):
    for idx, name in enumerate(FIELDS):
        if name == text:
            return idx
    return -1


def split_filter(token):
    if "=" not in token:
        return None, None
    key, value = token.split("=", 1)
    if not key or not value:
        return None, None
    return key, value
