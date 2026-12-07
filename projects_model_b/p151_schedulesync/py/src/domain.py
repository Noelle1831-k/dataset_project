"""Schedule domain entities, constants, builders, and invariant checks."""
from lexer import parse_uint, valid_token

PLANNED = "PLANNED"
DONE = "DONE"
SKIPPED = "SKIPPED"
STATUSES = (PLANNED, DONE, SKIPPED)
MIN_PRIORITY, MAX_PRIORITY = 1, 5
MIN_START, MAX_START = 0, 1439
MIN_DURATION, MAX_DURATION = 1, 480
TRANSITIONS = {
    PLANNED: (PLANNED, DONE, SKIPPED),
    DONE: (PLANNED, DONE),
    SKIPPED: (PLANNED, SKIPPED),
}


class Task:
    """One scheduled activity in the synchronized registry."""

    def __init__(self, task_id, title, priority, start, duration, status):
        self.id = task_id
        self.title = title
        self.priority = priority
        self.start = start
        self.duration = duration
        self.status = status

    def clone(self):
        return Task(self.id, self.title, self.priority, self.start,
                    self.duration, self.status)


def build_task(pairs):
    """Build a task from REGISTER fields, returning (task, error_code)."""
    allowed = ("id", "title", "priority", "start", "duration")
    for key in pairs:
        if key not in allowed:
            return None, "ARG"
    for key in allowed:
        if key not in pairs:
            return None, "ARG"
    task_id, title = pairs["id"], pairs["title"]
    if not valid_token(task_id, 20) or not valid_token(title, 24):
        return None, "ARG"
    values = {}
    for key in ("priority", "start", "duration"):
        number = parse_uint(pairs[key])
        if number is None:
            return None, "FORMAT"
        values[key] = number
    if not MIN_PRIORITY <= values["priority"] <= MAX_PRIORITY:
        return None, "RANGE"
    if not MIN_START <= values["start"] <= MAX_START:
        return None, "RANGE"
    if not MIN_DURATION <= values["duration"] <= MAX_DURATION:
        return None, "RANGE"
    return Task(task_id, title, values["priority"], values["start"],
                values["duration"], PLANNED), None


def update_task(task, pairs):
    """Apply legal UPDATE fields and state transition to a copied task."""
    allowed = ("title", "priority", "start", "duration", "status")
    for key in pairs:
        if key not in allowed:
            return None, "ARG"
    if len(pairs) == 0:
        return None, "ARG"
    result = task.clone()
    if "title" in pairs:
        if not valid_token(pairs["title"], 24):
            return None, "ARG"
        result.title = pairs["title"]
    for key in ("priority", "start", "duration"):
        if key not in pairs:
            continue
        value = parse_uint(pairs[key])
        if value is None:
            return None, "FORMAT"
        setattr(result, key, value)
    if not MIN_PRIORITY <= result.priority <= MAX_PRIORITY:
        return None, "RANGE"
    if not MIN_START <= result.start <= MAX_START:
        return None, "RANGE"
    if not MIN_DURATION <= result.duration <= MAX_DURATION:
        return None, "RANGE"
    final_status = result.status
    if "status" in pairs:
        final_status = pairs["status"]
        if final_status not in STATUSES:
            return None, "ARG"
        if final_status not in TRANSITIONS[task.status]:
            return None, "STATE"
        result.status = final_status
    moved = any(key in pairs for key in ("priority", "start", "duration"))
    if moved and final_status != PLANNED:
        return None, "STATE"
    return result, None


def overlaps(first, second):
    """Return whether two PLANNED tasks intersect in half-open time."""
    if first.status != PLANNED or second.status != PLANNED:
        return False
    return (first.start < second.start + second.duration
            and second.start < first.start + first.duration)


def format_task(task):
    """Render one canonical TASK output record."""
    return ("TASK id={} title={} priority={} start={} duration={} "
            "status={}".format(task.id, task.title, task.priority,
                               task.start, task.duration, task.status))
