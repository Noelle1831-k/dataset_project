"""Task entity builders, status constants, and invariant checks."""

from dataclasses import dataclass

from lexer import LexError, clean_word, parse_uint

PENDING = "pending"
DONE = "done"
STATUSES = (PENDING, DONE)
MAX_TASKS = 256


@dataclass
class Task:
    """One scheduled task with a requested start minute."""

    task_id: int
    title: str
    pri: int
    duration: int
    slot: int
    status: str
    tag: str

    def line(self):
        """Render the canonical FILTER record."""
        return (
            f"TASK id={self.task_id} pri={self.pri} dur={self.duration} "
            f"slot={self.slot} status={self.status} tag={self.tag} title={self.title}"
        )

    def encode(self):
        """Encode a task into the compact journal alphabet."""
        return "|".join(
            (str(self.task_id), str(self.pri), str(self.duration), str(self.slot),
             self.status, self.tag, self.title)
        )


def _status(raw):
    value = raw.lower()
    if value not in STATUSES:
        raise LexError("ARG")
    return value


def build_task(task_id, args):
    """Build a new pending task from ADD arguments."""
    from lexer import require_keys

    require_keys(args, {"title", "pri", "dur", "slot", "tag"}, 4)
    title = clean_word(args.get("title", ""), "title", 32)
    tag = clean_word(args.get("tag", "general"), "tag", 16)
    return Task(
        task_id, title, parse_uint(args["pri"], 1, 5),
        parse_uint(args["dur"], 1, 1440), parse_uint(args["slot"], 0, 1439),
        PENDING, tag,
    )


def apply_update(task, args):
    """Apply validated field changes in place; return the changed field count."""
    from lexer import require_keys

    allowed = {"title", "pri", "dur", "slot", "tag", "status"}
    require_keys(args, allowed, 1)
    title = clean_word(args["title"], "title", 32) if "title" in args else task.title
    pri = parse_uint(args["pri"], 1, 5) if "pri" in args else task.pri
    duration = parse_uint(args["dur"], 1, 1440) if "dur" in args else task.duration
    slot = parse_uint(args["slot"], 0, 1439) if "slot" in args else task.slot
    tag = clean_word(args["tag"], "tag", 16) if "tag" in args else task.tag
    status = _status(args["status"]) if "status" in args else task.status
    task.title = title
    task.pri = pri
    task.duration = duration
    task.slot = slot
    task.tag = tag
    task.status = status
    return len(args)


def decode_task(fields):
    """Rebuild a task from the journal alphabet."""
    if len(fields) != 7:
        raise ValueError("bad task record")
    return Task(
        int(fields[0]), fields[6], int(fields[1]), int(fields[2]),
        int(fields[3]), fields[4], fields[5],
    )
