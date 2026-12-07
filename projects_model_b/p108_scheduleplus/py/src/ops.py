"""Stateful task operations, validation policy and journal side effects."""

from domain import (
    DUR_MAX,
    DUR_MIN,
    PRI_MAX,
    PRI_MIN,
    PROG_MAX,
    PROG_MIN,
    START_MAX,
    START_MIN,
    TAG_LIMIT,
    TITLE_LIMIT,
    DomainError,
    apply_progress,
    build_task,
    clone_task,
)
from lexer import LexError, parse_int, valid_id, valid_label

ADD_REQUIRED = ("id", "title", "dur", "pri", "start")
ADD_KEYS = {"id", "title", "dur", "pri", "start", "tag"}
UPDATE_KEYS = {"id", "dur", "pri", "start", "progress", "title", "tag"}
MUTABLE = ("dur", "pri", "start", "progress", "title", "tag")


class OperationEngine:
    """Applies validated commands to a registry while recording history."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def add(self, pairs):
        for key in ADD_REQUIRED:
            if key not in pairs:
                raise DomainError("BAD_ARG")
        tid = pairs["id"]
        if not valid_id(tid):
            raise DomainError("BAD_ARG")
        title = pairs["title"]
        tag = pairs.get("tag", "general")
        if not valid_label(title, TITLE_LIMIT) or not valid_label(tag, TAG_LIMIT):
            raise DomainError("BAD_ARG")
        dur = parse_int(pairs["dur"], DUR_MIN, DUR_MAX)
        pri = parse_int(pairs["pri"], PRI_MIN, PRI_MAX)
        start = parse_int(pairs["start"], START_MIN, START_MAX)
        if self.registry.has(tid):
            raise DomainError("DUP_ID")
        task = build_task(tid, title, dur, pri, start, tag)
        self.registry.insert(task)
        self.journal.record("ADD", self.registry)
        return ["OK ADD %s %s" % (tid, task.status())]

    def update(self, pairs):
        if "id" not in pairs:
            raise DomainError("BAD_ARG")
        tid = pairs["id"]
        if not valid_id(tid):
            raise DomainError("BAD_ARG")
        task = self.registry.get(tid)
        if task is None:
            raise DomainError("NOT_FOUND")
        if not any(key in pairs for key in MUTABLE):
            raise DomainError("BAD_ARG")
        draft = clone_task(task)
        for key in MUTABLE:
            if key not in pairs:
                continue
            raw = pairs[key]
            if key == "title":
                if not valid_label(raw, TITLE_LIMIT):
                    raise DomainError("BAD_ARG")
                draft.title = raw
            elif key == "tag":
                if not valid_label(raw, TAG_LIMIT):
                    raise DomainError("BAD_ARG")
                draft.tag = raw
            elif key == "dur":
                draft.dur = parse_int(raw, DUR_MIN, DUR_MAX)
            elif key == "pri":
                draft.pri = parse_int(raw, PRI_MIN, PRI_MAX)
            elif key == "start":
                draft.start = parse_int(raw, START_MIN, START_MAX)
            else:
                apply_progress(draft, parse_int(raw, PROG_MIN, PROG_MAX))
        self.registry.insert(draft)
        self.journal.record("UPDATE", self.registry)
        return ["OK UPDATE %s %s" % (tid, draft.status())]

    def remove(self, pairs):
        if "id" not in pairs:
            raise DomainError("BAD_ARG")
        tid = pairs["id"]
        if not valid_id(tid):
            raise DomainError("BAD_ARG")
        if not self.registry.has(tid):
            raise DomainError("NOT_FOUND")
        self.registry.remove(tid)
        self.journal.record("REMOVE", self.registry)
        return ["OK REMOVE %s %d" % (tid, self.registry.count())]

    def inspect(self, pairs):
        if "id" not in pairs:
            raise DomainError("BAD_ARG")
        tid = pairs["id"]
        if not valid_id(tid):
            raise DomainError("BAD_ARG")
        task = self.registry.get(tid)
        if task is None:
            raise DomainError("NOT_FOUND")
        line = "TASK id=%s title=%s dur=%d pri=%d start=%d progress=%d tag=%s status=%s"
        return [line % (task.tid, task.title, task.dur, task.pri, task.start,
                        task.progress, task.tag, task.status())]

    def rollback(self, pairs):
        if "n" not in pairs:
            raise DomainError("BAD_ARG")
        steps = parse_int(pairs["n"], 1, 100000)
        if steps > self.journal.depth():
            raise DomainError("RANGE")
        count = self.journal.rollback(steps, self.registry)
        return ["ROLLBACK n=%d tasks=%d" % (steps, count)]
