"""Line tokenizer and strict integer/argument validation helpers."""

MAX_TITLE = 80
INT_LIMIT = 1000000000


def tokenize(line):
    """Split a raw input line into whitespace tokens."""
    return line.split()


def parse_int(token):
    """Parse a signed decimal integer, rejecting junk and overflow."""
    if token is None:
        return None
    text = token.strip()
    if text == "":
        return None
    body = text[1:] if text[0] in "+-" else text
    if text[0] == "+":
        return None
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body)
    if text[0] == "-":
        value = -value
    if value > INT_LIMIT or value < -INT_LIMIT:
        return None
    return value


def in_range(value, low, high):
    """Return True when value is an integer inside the closed range."""
    if value is None:
        return False
    return low <= value <= high


def normalize_title(tokens):
    """Collapse whitespace and validate the title length."""
    title = " ".join(tokens)
    if len(title) < 1 or len(title) > MAX_TITLE:
        return None
    for ch in title:
        if ord(ch) < 32 or ord(ch) > 126:
            return None
    return title


def parse_status(token):
    """Map a status filter token to TODO/DONE/ALL or None."""
    if token is None:
        return None
    upper = token.upper()
    if upper in ("TODO", "DONE", "ALL"):
        return upper
    return None


def parse_add(tokens):
    """Validate an ADD argument vector, returning a field dict or None."""
    if len(tokens) < 5:
        return None
    task_id = parse_int(tokens[0])
    priority = parse_int(tokens[1])
    duration = parse_int(tokens[2])
    deadline = parse_int(tokens[3])
    if not in_range(task_id, 1, 999999):
        return None
    if not in_range(priority, 1, 5):
        return None
    if not in_range(duration, 1, 1440):
        return None
    if not in_range(deadline, 0, 20000):
        return None
    title = normalize_title(tokens[4:])
    if title is None:
        return None
    return {
        "id": task_id,
        "priority": priority,
        "duration": duration,
        "deadline": deadline,
        "title": title,
    }


def parse_update(tokens):
    """Validate an UPDATE argument vector, returning a field dict or None."""
    if len(tokens) != 4:
        return None
    task_id = parse_int(tokens[0])
    priority = parse_int(tokens[1])
    duration = parse_int(tokens[2])
    deadline = parse_int(tokens[3])
    if not in_range(task_id, 1, 999999):
        return None
    if not in_range(priority, 1, 5):
        return None
    if not in_range(duration, 1, 1440):
        return None
    if not in_range(deadline, 0, 20000):
        return None
    return {
        "id": task_id,
        "priority": priority,
        "duration": duration,
        "deadline": deadline,
    }


def parse_id(tokens):
    """Validate a single-id argument vector."""
    if len(tokens) != 1:
        return None
    task_id = parse_int(tokens[0])
    if not in_range(task_id, 1, 999999):
        return None
    return task_id
