"""State-changing commands and the priority block planner."""

import history
import parser
import query
from store import (CAPACITY, find_task, insert_task, new_task, remove_task,
                   clear_schedule)


def add_task(state, tokens):
    if len(tokens) != 6 or not parser.valid_task_args(tokens[1:]):
        return ["ERR ARG"]
    task_id = tokens[1]
    if find_task(state, task_id) is not None:
        return ["ERR DUP_ID"]
    if len(state["tasks"]) >= CAPACITY:
        return ["ERR CAPACITY"]
    task = new_task(task_id, tokens[2], parser.parse_int(tokens[3]),
                    parser.parse_int(tokens[4]), parser.parse_int(tokens[5]))
    history.record(state, "ADD")
    insert_task(state, task)
    return ["OK ADD " + task_id]


def update_task(state, tokens):
    if len(tokens) != 5:
        return ["ERR ARG"]
    values = [parser.parse_uint(tokens[2], 1, 5),
              parser.parse_uint(tokens[3], 1, 1440),
              parser.parse_uint(tokens[4], 0, 100000)]
    if not parser.valid_id(tokens[1]) or None in values:
        return ["ERR ARG"]
    task = find_task(state, tokens[1])
    if task is None:
        return ["ERR NOT_FOUND"]
    if task["status"] != 0:
        return ["ERR STATE"]
    history.record(state, "UPDATE")
    task["priority"] = values[0]
    task["duration"] = values[1]
    task["deadline"] = values[2]
    task["start"] = -1
    task["end"] = -1
    return ["OK UPDATE " + tokens[1]]


def delete_task(state, tokens):
    if len(tokens) != 2 or not parser.valid_id(tokens[1]):
        return ["ERR ARG"]
    task = find_task(state, tokens[1])
    if task is None:
        return ["ERR NOT_FOUND"]
    history.record(state, "DELETE")
    remove_task(state, tokens[1])
    return ["OK DELETE " + tokens[1]]


def complete_task(state, tokens):
    if len(tokens) != 2 or not parser.valid_id(tokens[1]):
        return ["ERR ARG"]
    task = find_task(state, tokens[1])
    if task is None:
        return ["ERR NOT_FOUND"]
    if task["status"] != 0:
        return ["ERR STATE"]
    history.record(state, "COMPLETE")
    task["status"] = 1
    task["start"] = -1
    task["end"] = -1
    return ["OK COMPLETE " + tokens[1]]


def plan_day(state, tokens):
    window = parser.parse_window(tokens)
    if window is None:
        return ["ERR ARG"]
    start, end = window
    history.record(state, "PLAN")
    clear_schedule(state)
    cursor = start
    placed = 0
    used = 0
    lines = []
    for task in query.schedule_order(state):
        block_end = cursor + task["duration"]
        if block_end > end:
            continue
        task["start"] = cursor
        task["end"] = block_end
        lines.append("SLOT %s %d %d" % (task["id"], cursor, block_end))
        cursor = block_end
        placed += 1
        used += task["duration"]
    state["last_start"] = start
    state["last_end"] = end
    state["last_used"] = used
    state["has_plan"] = True
    return ["PLAN %d %d" % (placed, used)] + lines
