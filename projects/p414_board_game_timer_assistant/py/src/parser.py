def tokenize(line):
    return line.strip().split()


def parse_int(text):
    if text is None or text == "":
        return None
    try:
        value = int(text, 10)
    except ValueError:
        return None
    return value


def in_range(value, low, high):
    if value is None:
        return False
    return low <= value <= high


def valid_player_id(value, count):
    if value is None:
        return False
    return 1 <= value <= count


def valid_name(text):
    if text is None or len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if "a" <= ch <= "z" or "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9" or ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_command(line):
    words = tokenize(line)
    if not words:
        return None
    command = words[0].upper()
    return command, words[1:]
