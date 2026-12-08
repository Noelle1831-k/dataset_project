"""Stateful schedule operations, policy validation, and journal coupling."""

from domain import build_update, make_task
from lexer import (parse_int, valid_id, valid_name, valid_start, valid_duration,
                   valid_priority, valid_steps)


def _number(token, validator):
    value = parse_int(token)
    if value is None:
        return None, "ERR ARG"
    if not validator(value):
        return None, "ERR RANGE"
    return value, None


def register(registry, journal, args):
    """Validate and insert one task, journaling the pre-mutation state."""
    if len(args) != 5:
        return ["ERR SYNTAX"]
    task_id, error = _number(args[0], valid_id)
    if error is not None:
        return [error]
    if not valid_name(args[1]):
        return ["ERR ARG"]
    start, error = _number(args[2], valid_start)
    if error is not None:
        return [error]
    duration, error = _number(args[3], valid_duration)
    if error is not None:
        return [error]
    priority, error = _number(args[4], valid_priority)
    if error is not None:
        return [error]
    if registry.contains(task_id):
        return ["ERR DUP"]
    task = make_task(task_id, args[1], start, duration, priority)
    journal.record(registry)
    registry.add(task)
    return ["OK REGISTER %d %d %d %d" % (task_id, start, duration, priority)]


def update(registry, journal, args):
    """Replace mutable scheduling fields while retaining the task identity."""
    if len(args) != 4:
        return ["ERR SYNTAX"]
    task_id, error = _number(args[0], valid_id)
    if error is not None:
        return [error]
    start, error = _number(args[1], valid_start)
    if error is not None:
        return [error]
    duration, error = _number(args[2], valid_duration)
    if error is not None:
        return [error]
    priority, error = _number(args[3], valid_priority)
    if error is not None:
        return [error]
    previous = registry.get(task_id)
    if previous is None:
        return ["ERR NOTFOUND"]
    task = build_update(previous, start, duration, priority)
    journal.record(registry)
    registry.replace(task)
    return ["OK UPDATE %d %d %d %d" % (task_id, start, duration, priority)]


def remove(registry, journal, args):
    """Delete one task with a recoverable history checkpoint."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    task_id, error = _number(args[0], valid_id)
    if error is not None:
        return [error]
    if not registry.contains(task_id):
        return ["ERR NOTFOUND"]
    journal.record(registry)
    registry.remove(task_id)
    return ["OK REMOVE %d %d" % (task_id, registry.count())]


def rollback(registry, journal, args):
    """Replay up to the requested number of persisted snapshots."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    steps, error = _number(args[0], valid_steps)
    if error is not None:
        return [error]
    applied = journal.rollback(registry, steps)
    return ["OK ROLLBACK %d %d" % (applied, registry.count())]
