"""Strict token and integer parsing for the workload protocol."""

MAX_TOKEN = 31
MAX_ID = 1000000
MAX_MINUTES = 100000


def split_line(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def parse_int(token, low, high):
    """Parse a plain decimal integer inside an inclusive range."""
    if token is None or token == "":
        return None
    for ch in token:
        if ch < "0" or ch > "9":
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def valid_token(token):
    """Validate a whitespace-free name, project, or skill token."""
    if token is None:
        return False
    size = len(token)
    if size < 1 or size > MAX_TOKEN:
        return False
    return token.isascii()


def validate_employee_args(args):
    """Convert ADD arguments, returning (record, error) without mutation."""
    if len(args) != 4:
        return None, "SYNTAX"
    emp_id = parse_int(args[0], 1, MAX_ID)
    capacity = parse_int(args[3], 1, MAX_MINUTES)
    if emp_id is None or capacity is None:
        return None, "ARG"
    if not valid_token(args[1]) or not valid_token(args[2]):
        return None, "ARG"
    return {"id": emp_id, "name": args[1], "skill": args[2], "capacity": capacity}, None


def validate_task_args(args):
    """Convert TASK arguments, returning (record, error) without mutation."""
    if len(args) != 5:
        return None, "SYNTAX"
    task_id = parse_int(args[0], 1, MAX_ID)
    effort = parse_int(args[3], 1, MAX_MINUTES)
    priority = parse_int(args[4], 1, 5)
    if task_id is None or effort is None or priority is None:
        return None, "ARG"
    if not valid_token(args[1]) or not valid_token(args[2]):
        return None, "ARG"
    return {
        "id": task_id,
        "project": args[1],
        "skill": args[2],
        "effort": effort,
        "priority": priority,
        "status": "pending",
        "emp": 0,
    }, None


def parse_task_id(args):
    """Parse a single task id command argument."""
    if len(args) != 1:
        return None, "SYNTAX"
    task_id = parse_int(args[0], 1, MAX_ID)
    if task_id is None:
        return None, "ARG"
    return task_id, None
