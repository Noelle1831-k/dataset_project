"""Stateful domain operations and policy normalisation rules."""

from domain import (STATUS_DONE, STATUS_OPEN, MAX_BUDGET, MAX_DUE,
                    MAX_PROGRESS, MAX_TASKS, build_project, valid_status)
from lexer import parse_int, parse_word, require_keys


def normalize_status(project, progress_given, new_progress, new_status):
    """Apply the DONE/progress coupling policy in a fixed order."""
    if new_status is None:
        if progress_given and new_progress < MAX_PROGRESS and project.status == STATUS_DONE:
            project.status = STATUS_OPEN
    if progress_given:
        project.progress = new_progress
    if new_status is not None:
        project.status = new_status
        if new_status == STATUS_DONE:
            project.progress = MAX_PROGRESS
    if project.progress == MAX_PROGRESS:
        project.status = STATUS_DONE
    elif project.status == STATUS_DONE and project.progress < MAX_PROGRESS:
        project.progress = MAX_PROGRESS


def apply_register(registry, journal, args):
    """Validate and insert a new OPEN project."""
    err = require_keys(args, ("id", "owner", "title", "budget", "due"))
    if err:
        return err, []
    pid = parse_word(args["id"], 32)
    if pid is None:
        return "BAD_ID", []
    owner = parse_word(args["owner"], 32)
    if owner is None:
        return "BAD_OWNER", []
    title = parse_word(args["title"], 32)
    if title is None:
        return "BAD_TITLE", []
    budget = parse_int(args["budget"], 0, MAX_BUDGET)
    if budget is None:
        return "BAD_BUDGET", []
    due = parse_int(args["due"], 0, MAX_DUE)
    if due is None:
        return "BAD_DUE", []
    if registry.contains(pid):
        return "DUPLICATE", []
    journal.record("REGISTER", pid, registry.clone_state())
    registry.add(build_project(pid, title, owner, budget, due))
    return None, ["OK REGISTER id=%s count=%d" % (pid, registry.size())]


def apply_update(registry, journal, args):
    """Patch progress/status/tasks and enforce the DONE invariants."""
    err = require_keys(args, ("id",), ("progress", "status", "tasks"))
    if err:
        return err, []
    pid = parse_word(args["id"], 32)
    if pid is None:
        return "BAD_ID", []
    project = registry.get(pid)
    if project is None:
        return "NOT_FOUND", []
    fields = ("progress", "status", "tasks")
    if not any(key in args for key in fields):
        return "ARG_MISSING", []
    progress_given = "progress" in args
    new_progress = 0
    if progress_given:
        new_progress = parse_int(args["progress"], 0, MAX_PROGRESS)
        if new_progress is None:
            return "BAD_PROGRESS", []
    new_status = None
    if "status" in args:
        new_status = valid_status(args["status"])
        if new_status is None:
            return "BAD_STATUS", []
    new_tasks = 0
    if "tasks" in args:
        new_tasks = parse_int(args["tasks"], 0, MAX_TASKS)
        if new_tasks is None:
            return "BAD_TASKS", []
    journal.record("UPDATE", pid, registry.clone_state())
    normalize_status(project, progress_given, new_progress, new_status)
    if "tasks" in args:
        project.tasks = new_tasks
    return None, ["OK UPDATE id=%s status=%s progress=%d tasks=%d"
                  % (project.pid, project.status, project.progress, project.tasks)]


def apply_remove(registry, journal, args):
    """Delete one project after id and existence validation."""
    err = require_keys(args, ("id",))
    if err:
        return err, []
    pid = parse_word(args["id"], 32)
    if pid is None:
        return "BAD_ID", []
    if not registry.contains(pid):
        return "NOT_FOUND", []
    journal.record("REMOVE", pid, registry.clone_state())
    registry.remove(pid)
    return None, ["OK REMOVE id=%s count=%d" % (pid, registry.size())]
