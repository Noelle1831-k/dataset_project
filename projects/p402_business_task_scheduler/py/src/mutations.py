"""Create, update, assign, progress and delete transitions with validation."""

import history
import store
from parser import is_word, parse_domain

ID_HIGH = 1000000
TITLE_LIMIT = 32


def apply_add(state, tokens):
    if len(tokens) != 7:
        return "ERR SYNTAX"
    task_id, err = parse_domain(tokens[1], 1, ID_HIGH)
    if err is not None:
        return err
    if not is_word(tokens[2], TITLE_LIMIT) or not is_word(tokens[3], TITLE_LIMIT):
        return "ERR ARG"
    priority, err = parse_domain(tokens[4], 1, 5)
    if err is not None:
        return err
    deadline, err = parse_domain(tokens[5], 0, 100000)
    if err is not None:
        return err
    effort, err = parse_domain(tokens[6], 1, 10000)
    if err is not None:
        return err
    if store.find_task(state, task_id) is not None:
        return "ERR EXISTS"
    if store.count_tasks(state) >= store.MAX_TASKS:
        return "ERR CAPACITY"
    task = store.make_task(task_id, tokens[2], tokens[3], priority, deadline, effort)
    store.insert_task(state, task)
    history.record(state, ("ADD", task_id))
    return "OK ADD %d" % task_id


def apply_update(state, tokens):
    if len(tokens) != 5:
        return "ERR SYNTAX"
    task_id, err = parse_domain(tokens[1], 1, ID_HIGH)
    if err is not None:
        return err
    priority, err = parse_domain(tokens[2], 1, 5)
    if err is not None:
        return err
    deadline, err = parse_domain(tokens[3], 0, 100000)
    if err is not None:
        return err
    effort, err = parse_domain(tokens[4], 1, 10000)
    if err is not None:
        return err
    task = store.find_task(state, task_id)
    if task is None:
        return "ERR NOTFOUND"
    history.record(state, ("UPDATE", task_id, task["priority"], task["deadline"], task["effort"]))
    task["priority"] = priority
    task["deadline"] = deadline
    task["effort"] = effort
    return "OK UPDATE %d" % task_id


def apply_assign(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    task_id, err = parse_domain(tokens[1], 1, ID_HIGH)
    if err is not None:
        return err
    if not is_word(tokens[2], TITLE_LIMIT):
        return "ERR ARG"
    task = store.find_task(state, task_id)
    if task is None:
        return "ERR NOTFOUND"
    history.record(state, ("ASSIGN", task_id, task["assignee"]))
    task["assignee"] = tokens[2]
    return "OK ASSIGN %d" % task_id


def apply_progress(state, tokens):
    if len(tokens) != 3:
        return "ERR SYNTAX"
    task_id, err = parse_domain(tokens[1], 1, ID_HIGH)
    if err is not None:
        return err
    percent, err = parse_domain(tokens[2], 0, 100)
    if err is not None:
        return err
    task = store.find_task(state, task_id)
    if task is None:
        return "ERR NOTFOUND"
    history.record(state, ("PROGRESS", task_id, task["progress"]))
    task["progress"] = percent
    return "OK PROGRESS %d" % task_id


def apply_del(state, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    task_id, err = parse_domain(tokens[1], 1, ID_HIGH)
    if err is not None:
        return err
    index = store.find_index(state, task_id)
    if index < 0:
        return "ERR NOTFOUND"
    task = store.remove_at(state, index)
    history.record(state, ("DEL", task_id, store.snapshot(task)))
    return "OK DEL %d" % task_id
