"""Task entity constructors, enums, and invariant checks."""
from lexer import CliError, parse_int

CATEGORIES = ("WORK", "PERSONAL", "HEALTH", "STUDY")
STATUSES = ("PENDING", "PLANNED")
TITLE_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


class Task:
    """Mutable scheduled-task record."""

    def __init__(self, task_id, title, category, priority, duration, deadline):
        self.id = task_id
        self.title = title
        self.category = category
        self.priority = priority
        self.duration = duration
        self.deadline = deadline
        self.status = "PENDING"
        self.start = -1

    def clone(self):
        copy = Task(self.id, self.title, self.category, self.priority,
                    self.duration, self.deadline)
        copy.status = self.status
        copy.start = self.start
        return copy


def parse_title(text):
    """Accept a compact identifier-like title of bounded length."""
    if len(text) > 32 or any(ch not in TITLE_CHARS for ch in text):
        raise CliError("BAD_ARG")
    return text


def parse_category(text):
    if text not in CATEGORIES:
        raise CliError("BAD_ARG")
    return text


def parse_status(text):
    if text not in STATUSES:
        raise CliError("BAD_ARG")
    return text


def build_task(fields):
    """Build a fresh PENDING task from an exact REGISTER payload."""
    task_id = parse_int(fields.get("id", ""), 1, 999999)
    title = parse_title(fields.get("title", ""))
    category = parse_category(fields.get("cat", ""))
    priority = parse_int(fields.get("priority", ""), 0, 100)
    duration = parse_int(fields.get("duration", ""), 1, 480)
    deadline = parse_int(fields.get("deadline", ""), 0, 1440)
    return Task(task_id, title, category, priority, duration, deadline)


def decode_update(key, value):
    """Decode one mutable field and return its canonical typed value."""
    if key == "title":
        return parse_title(value)
    if key == "cat":
        return parse_category(value)
    if key == "status":
        return parse_status(value)
    if key == "priority":
        return parse_int(value, 0, 100)
    if key == "duration":
        return parse_int(value, 1, 480)
    if key == "deadline":
        return parse_int(value, 0, 1440)
    raise CliError("BAD_ARG")


def assign_field(task, key, value):
    """Apply a decoded field value to an existing task."""
    if key == "title":
        task.title = value
    elif key == "cat":
        task.category = value
    elif key == "status":
        task.status = value
        if value == "PENDING":
            task.start = -1
    elif key == "priority":
        task.priority = value
    elif key == "duration":
        task.duration = value
    elif key == "deadline":
        task.deadline = value
    else:
        raise CliError("BAD_ARG")
