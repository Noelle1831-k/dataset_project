"""Token and scalar decoding for the line protocol."""
class CliError(Exception):
    """Carries a stable error code to the CLI boundary."""
    def __init__(self, code):
        super().__init__(code)
        self.code = code
def as_int(text):
    """Parse an optionally signed base-10 integer."""
    if text is None:
        raise CliError("ERR ARG")
    body = text[1:] if text[:1] in ("+", "-") else text
    if not body or not body.isdigit():
        raise CliError("ERR ARG")
    return int(text)
def parse_fields(tokens):
    """Decode unique key=value fields from command tokens."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise CliError("ERR SYNTAX")
        key, value = token.split("=", 1)
        key = key.lower()
        if not key or not value or key in fields:
            raise CliError("ERR SYNTAX")
        fields[key] = value
    return fields
def parse_line(line):
    """Split a physical line into uppercase verb and field map."""
    parts = line.strip().split()
    if not parts:
        return None, {}
    return parts[0].upper(), parse_fields(parts[1:])
def require(fields, names):
    """Ensure all required fields are present; reject unknown fields."""
    allowed = set(names)
    if set(fields) - allowed or not allowed.issubset(fields):
        raise CliError("ERR ARG")
