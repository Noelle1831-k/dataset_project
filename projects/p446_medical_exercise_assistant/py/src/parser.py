"""Strict token and integer parsing for the line protocol."""

CONDITIONS = {"CARDIAC", "ORTHO", "NEURO", "PULMONARY", "METABOLIC"}


def tokenize(line):
    """Split a protocol line into whitespace-delimited fields."""
    return line.strip().split()


def parse_int(text, low, high):
    """Parse a bounded decimal integer, returning None when malformed."""
    if text is None or text == "":
        return None
    if text[0] == "+":
        return None
    if text[0] == "-" and len(text) == 1:
        return None
    start = 1 if text[0] == "-" else 0
    for index in range(start, len(text)):
        if text[index] < "0" or text[index] > "9":
            return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def valid_word(text, maximum=32):
    """Accept compact single-token identifiers without control characters."""
    if text is None or len(text) == 0 or len(text) > maximum:
        return False
    for char in text:
        if char.isspace() or not (char.isalnum() or char in "_-"):
            return False
    return True


def valid_condition(text):
    """Return whether text is a supported rehabilitation condition."""
    return text in CONDITIONS


def parse_exercise(tokens):
    """Validate the six fields of an ADD command."""
    if len(tokens) != 7:
        return None
    exercise_id = parse_int(tokens[1], 1, 1000000)
    if exercise_id is None or not valid_word(tokens[2]):
        return None
    condition = tokens[3]
    if not valid_condition(condition):
        return None
    difficulty = parse_int(tokens[4], 1, 5)
    reps = parse_int(tokens[5], 1, 500)
    minutes = parse_int(tokens[6], 1, 120)
    if difficulty is None or reps is None or minutes is None:
        return None
    return {
        "id": exercise_id,
        "name": tokens[2],
        "condition": condition,
        "difficulty": difficulty,
        "target_reps": reps,
        "target_minutes": minutes,
    }
