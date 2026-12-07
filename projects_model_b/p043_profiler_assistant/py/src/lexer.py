"""Line tokenizer and typed request decoder for the profiler CLI."""

MAX_LINE = 2048
FIELD_BOUNDS = {"cpu": (0, 1000000), "mem": (0, 1000000),
                "io": (0, 1000000), "calls": (1, 100000)}
FILTER_FIELDS = ("cpu", "mem", "io", "calls")
LEADERBOARD_FIELDS = ("cpu", "mem", "io", "calls", "total")
VALID_ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


class LexError(Exception):
    """A request decoding failure carrying a stable protocol code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Request:
    """Decoded command verb together with its typed arguments."""

    def __init__(self, verb, args):
        self.verb = verb
        self.args = args


def tokenize(raw):
    """Split one physical input line, rejecting blank and oversized lines."""
    text = raw.rstrip("\r\n")
    if len(text) > MAX_LINE:
        raise LexError("SYNTAX")
    text = text.strip()
    if not text:
        return None
    return text.split()


def parse_int(text, low, high):
    """Parse a decimal integer inside inclusive bounds without float use."""
    digits = text[1:] if text.startswith("-") else text
    if not digits or any(ch < "0" or ch > "9" for ch in digits):
        raise LexError("ARG")
    if len(digits) > 9:
        raise LexError("RANGE")
    value = int(digits)
    if text.startswith("-"):
        value = -value
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(text):
    """Validate and return a profile identifier."""
    if not text or len(text) > 16 or any(ch not in VALID_ID_CHARS for ch in text):
        raise LexError("ARG")
    return text


def _decode_fields(tokens):
    if not tokens:
        raise LexError("SYNTAX")
    fields = {}
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key:
            raise LexError("SYNTAX")
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return fields


def _expect(fields, required, optional=()):
    for key in required:
        if key not in fields:
            raise LexError("SYNTAX")
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("ARG")


def _metric(fields, key, lookup=FIELD_BOUNDS):
    low, high = lookup[key]
    return parse_int(fields[key], low, high)


def _parse_register(fields):
    _expect(fields, ("id", "cpu", "mem", "io", "calls"))
    return {"id": parse_id(fields["id"]), "cpu": _metric(fields, "cpu"),
            "mem": _metric(fields, "mem"), "io": _metric(fields, "io"),
            "calls": _metric(fields, "calls")}


def _parse_filter(fields):
    _expect(fields, ("field", "min", "max"), ("sort", "top"))
    field = fields["field"]
    if field not in FILTER_FIELDS:
        raise LexError("ARG")
    low, high = FIELD_BOUNDS[field]
    minimum = parse_int(fields["min"], low, high)
    maximum = parse_int(fields["max"], low, high)
    if minimum > maximum:
        raise LexError("RANGE")
    sort = fields.get("sort", "id")
    if sort != "id" and sort not in FILTER_FIELDS:
        raise LexError("ARG")
    top = parse_int(fields["top"], 1, 100) if "top" in fields else 0
    return {"field": field, "min": minimum, "max": maximum,
            "sort": sort, "top": top}


def parse_request(raw):
    """Decode a full command line into a Request or raise LexError."""
    tokens = tokenize(raw)
    if tokens is None:
        return None
    verb, rest = tokens[0], tokens[1:]
    if verb in ("EXIT", "QUIT"):
        if rest:
            raise LexError("SYNTAX")
        return Request(verb, {})
    if verb not in ("REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
                    "FILTER", "LEADERBOARD", "REPORT"):
        raise LexError("UNKNOWN")
    if verb == "REPORT" and not rest:
        return Request(verb, {})
    if verb == "ROLLBACK" and not rest:
        return Request(verb, {"steps": 1})
    fields = _decode_fields(rest)
    if verb == "REGISTER":
        return Request(verb, _parse_register(fields))
    if verb == "UPDATE":
        _expect(fields, ("id", "field", "value"))
        field = fields["field"]
        if field not in FILTER_FIELDS:
            raise LexError("ARG")
        low, high = FIELD_BOUNDS[field]
        return Request(verb, {"id": parse_id(fields["id"]), "field": field,
                              "value": parse_int(fields["value"], low, high)})
    if verb == "REMOVE":
        _expect(fields, ("id",))
        return Request(verb, {"id": parse_id(fields["id"])})
    if verb == "ROLLBACK":
        _expect(fields, (), ("steps",))
        steps = parse_int(fields["steps"], 1, 1000) if "steps" in fields else 1
        return Request(verb, {"steps": steps})
    if verb == "FILTER":
        return Request(verb, _parse_filter(fields))
    if verb == "LEADERBOARD":
        _expect(fields, ("metric", "top"))
        metric = fields["metric"]
        if metric not in LEADERBOARD_FIELDS:
            raise LexError("ARG")
        return Request(verb, {"metric": metric,
                              "top": parse_int(fields["top"], 1, 100)})
    _expect(fields, (), ("id",))
    return Request(verb, {"id": parse_id(fields["id"])} if "id" in fields else {})
