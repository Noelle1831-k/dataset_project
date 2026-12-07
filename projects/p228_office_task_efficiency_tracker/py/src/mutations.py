"""State transitions for create / log / finish / delete with validation."""

import parser
import store


def _add(store_obj, args):
    if len(args) != 5:
        return "ARG", []
    tid, name, category, deadline_tok, estimate_tok = args
    if not parser.is_word(tid) or not parser.is_word(name):
        return "ARG", []
    if not parser.is_word(category):
        return "ARG", []
    deadline = parser.parse_nonneg(deadline_tok)
    estimate = parser.parse_positive(estimate_tok)
    if deadline is None or estimate is None or estimate > 100000:
        return "ARG", []
    if store_obj.has(tid):
        return "DUP", []
    task = store.Task(tid, name, category, deadline, estimate)
    if not store_obj.insert(task):
        return "ARG", []
    return None, ["OK ADD " + tid]


def _log(store_obj, args):
    if len(args) != 2:
        return "ARG", []
    tid = args[0]
    minutes = parser.parse_positive(args[1])
    if not parser.is_word(tid) or minutes is None or minutes > 100000:
        return "ARG", []
    task = store_obj.find(tid)
    if task is None:
        return "NOENT", []
    if task.is_finished():
        return "STATE", []
    task.spent += minutes
    if task.status == store.STATUS_OPEN:
        task.status = store.STATUS_ACTIVE
    store_obj.mutations += 1
    return None, ["OK LOG " + tid + " " + str(task.spent)]


def _done(store_obj, args):
    if len(args) != 2:
        return "ARG", []
    tid = args[0]
    day = parser.parse_nonneg(args[1])
    if not parser.is_word(tid) or day is None:
        return "ARG", []
    task = store_obj.find(tid)
    if task is None:
        return "NOENT", []
    if task.is_finished():
        return "STATE", []
    task.status = store.STATUS_DONE
    task.done_day = day
    store_obj.mutations += 1
    late = 1 if task.is_overdue() else 0
    return None, ["OK DONE " + tid + " " + str(late)]


def _del(store_obj, args):
    if len(args) != 1 or not parser.is_word(args[0]):
        return "ARG", []
    tid = args[0]
    if not store_obj.has(tid):
        return "NOENT", []
    store_obj.remove(tid)
    return None, ["OK DEL " + tid]


HANDLERS = {
    "ADD": _add,
    "LOG": _log,
    "DONE": _done,
    "DEL": _del,
}


def apply_mutation(store_obj, verb, args):
    """Dispatch one mutating verb; return (err_code, output_lines)."""
    handler = HANDLERS.get(verb)
    if handler is None:
        return "CMD", []
    return handler(store_obj, args)
