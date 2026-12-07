"""Tokenizer and validation helpers shared by every ScheduleTracker command."""

MAX_DAY = 6
MAX_END = 1440
MAX_DUR = 1440
MAX_PRIO = 100
MAX_TITLE = 20
MAX_ID = 16
TITLE_EXTRA = "_-."
ID_EXTRA = "_-"


class CommandError(Exception):
    """Carries the exact ERR code printed to stdout."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.split()


def is_int_token(text):
    """True when the token is an optionally signed decimal integer."""
    if text is None or len(text) == 0:
        return False
    body = text[1:] if text[0] in "+-" else text
    if len(body) == 0:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(text):
    """Parse an integer token, or raise E_ARG."""
    if not is_int_token(text):
        raise CommandError("E_ARG")
    return int(text)


def parse_uint(text):
    """Parse a non-negative integer token."""
    value = parse_int(text)
    if value < 0:
        raise CommandError("E_DOMAIN")
    return value


def _chars_ok(text, extra):
    if len(text) == 0:
        return False
    for ch in text:
        if ch.isalpha() or ch.isdigit():
            continue
        if ch in extra:
            continue
        return False
    return True


def valid_id(text):
    """Ids are short and free of whitespace and punctuation."""
    if text is None or len(text) > MAX_ID:
        return False
    return _chars_ok(text, ID_EXTRA)


def valid_title(text):
    """Titles are a single protocol token with a bounded length."""
    if text is None or len(text) > MAX_TITLE:
        return False
    return _chars_ok(text, TITLE_EXTRA)


def require_id(text):
    if not valid_id(text):
        raise CommandError("E_ARG")
    return text


def check_day(value):
    if value < 0 or value > MAX_DAY:
        raise CommandError("E_DOMAIN")
    return value


def check_span(start, dur):
    """Validate a slot against the 24 hour day boundary."""
    if start < 0 or dur < 1 or dur > MAX_DUR:
        raise CommandError("E_DOMAIN")
    if start + dur > MAX_END:
        raise CommandError("E_DOMAIN")
    return start + dur


def check_prio(value):
    if value < 1 or value > MAX_PRIO:
        raise CommandError("E_DOMAIN")
    return value


def check_status(text):
    if text == "OPEN" or text == "DONE":
        return text
    raise CommandError("E_ARG")
