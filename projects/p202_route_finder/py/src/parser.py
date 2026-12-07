import re

ROAD_RE = re.compile(r"^[A-Za-z0-9_]{1,16}$")

class ParseError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code

def arity(args, n):
    if len(args) != n:
        raise ParseError("BAD_ARGS")

def to_int(tok):
    try:
        return int(tok, 10)
    except (TypeError, ValueError):
        raise ParseError("BAD_ARGS")

def bounded(tok, lo, hi):
    value = to_int(tok)
    if value < lo or value > hi:
        raise ParseError("DOMAIN")
    return value

def road_id(tok):
    if not ROAD_RE.match(tok):
        raise ParseError("DOMAIN")
    return tok

def parse_add(args):
    arity(args, 6)
    return (road_id(args[0]), bounded(args[1], 1, 9999), bounded(args[2], 1, 9999),
            bounded(args[3], 1, 1000000), bounded(args[4], 1, 10), bounded(args[5], 1, 10))

def parse_update(args):
    arity(args, 4)
    return (road_id(args[0]), bounded(args[1], 1, 1000000),
            bounded(args[2], 1, 10), bounded(args[3], 1, 10))

def parse_delete(args):
    arity(args, 1)
    return road_id(args[0])

def parse_route(args):
    arity(args, 2)
    return (bounded(args[0], 1, 9999), bounded(args[1], 1, 9999))

def parse_rank(args):
    arity(args, 3)
    return (bounded(args[0], 1, 2000), bounded(args[1], 1, 10), bounded(args[2], 1, 10))
