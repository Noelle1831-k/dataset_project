"""Strict token, identifier, range, and command-argument parsers."""

from store import CONDS, MAX_TAGS, SCORES

RANK_KEYS = ["VALUE", "QTY", "COND", "NAME"]
UPDATE_FIELDS = ["QTY", "COND", "FOLDER", "NAME", "TAG"]


class CliError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def fail(code):
    raise CliError(code)


def words(line):
    return line.strip().split()


def parse_int(token, low, high):
    if not token or not token.isdigit():
        fail("ARG")
    if len(token) > 4:
        fail("ARG")
    value = int(token)
    if value < low or value > high:
        fail("ARG")
    return value


def parse_ident(token, low, high):
    if len(token) < low or len(token) > high:
        fail("ARG")
    for ch in token:
        if not (ch.isascii() and (ch.isalnum() or ch == "_")):
            fail("ARG")
    return token.upper()


def parse_condition(token):
    cond = token.upper()
    if cond not in CONDS:
        fail("DOMAIN")
    return cond


def parse_tags(arg):
    if arg == "-":
        return []
    parts = arg.split(",")
    if len(parts) > MAX_TAGS:
        fail("LIMIT")
    tags = []
    for part in parts:
        tag = parse_ident(part, 1, 10)
        if tag in tags:
            fail("DUPLICATE")
        tags.append(tag)
    return sorted(tags)


def parse_search(args):
    if len(args) != 4:
        fail("SYNTAX")
    folder = None if args[0] == "*" else parse_ident(args[0], 1, 12)
    tag = None if args[1] == "*" else parse_ident(args[1], 1, 10)
    minimum = None if args[2] == "*" else parse_condition(args[2])
    min_qty = parse_int(args[3], 0, 99)
    return folder, tag, minimum, min_qty


def parse_rank(args):
    if len(args) != 2:
        fail("SYNTAX")
    count = parse_int(args[0], 1, 64)
    key = args[1].upper()
    if key not in RANK_KEYS:
        fail("DOMAIN")
    return count, key


def parse_update(args):
    if len(args) != 3:
        fail("SYNTAX")
    cid = parse_int(args[0], 1, 9999)
    field = args[1].upper()
    if field not in UPDATE_FIELDS:
        fail("DOMAIN")
    raw = args[2]
    if field == "QTY":
        value = parse_int(raw, 0, 99)
    elif field == "COND":
        value = parse_condition(raw)
    elif field == "FOLDER":
        value = parse_ident(raw, 1, 12)
    elif field == "NAME":
        value = parse_ident(raw, 1, 18)
    else:
        if len(raw) < 2 or raw[0] not in "+-":
            fail("ARG")
        value = (raw[0], parse_ident(raw[1:], 1, 10))
    return cid, field, value


def min_score(cond):
    return SCORES[cond]
