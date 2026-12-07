"""Token, integer and domain parsers shared by the StaffMaster engine."""

ROLES = ("DEV", "OPS", "SALES", "HR")
TASKS = ("IDLE", "DEV", "OPS", "SALES", "SUPPORT", "HR")
TASK_BONUS = {"IDLE": 0, "DEV": 5, "OPS": 3, "SALES": 4, "SUPPORT": 2, "HR": 1}


class CommandError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    return line.strip().split()


def parse_int(token, low=None, high=None):
    if token is None or token == "":
        raise CommandError("ARG")
    body = token[1:] if token[0] in "+-" else token
    if body == "" or not body.isdigit():
        raise CommandError("ARG")
    value = int(token)
    if low is not None and value < low:
        raise CommandError("RANGE")
    if high is not None and value > high:
        raise CommandError("RANGE")
    return value


def valid_token(token):
    if token is None or not (1 <= len(token) <= 24):
        return False
    for ch in token:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def norm_upper(token):
    return token.upper() if token is not None else ""


def parse_role(token):
    role = norm_upper(token)
    if role not in ROLES:
        raise CommandError("ROLE")
    return role


def parse_task(token):
    task = norm_upper(token)
    if task not in TASKS:
        raise CommandError("TASK")
    return task


def clamp(value, low, high):
    if value < low:
        return low
    if value > high:
        return high
    return value


def task_bonus(task):
    return TASK_BONUS.get(task, 0)
