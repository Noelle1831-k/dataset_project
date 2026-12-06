"""State transitions for employees and tasks, with inverse recording."""

from parser import parse_int, parse_task_id, validate_employee_args, validate_task_args
from store import emp_load, find_emp, find_task, insert_emp, insert_task, remove_task
import history
import query


def cmd_add(store, args):
    """Create an employee after validating the complete record."""
    record, error = validate_employee_args(args)
    if error is not None:
        return ["ERR " + error]
    if find_emp(store, record["id"]) >= 0:
        return ["ERR DUP_EMP"]
    history.record_emp_add(store, record)
    insert_emp(store, record)
    return ["OK EMP " + str(record["id"])]


def cmd_task(store, args):
    """Create a pending task with no assigned employee."""
    record, error = validate_task_args(args)
    if error is not None:
        return ["ERR " + error]
    if find_task(store, record["id"]) >= 0:
        return ["ERR DUP_TASK"]
    history.record_task_add(store, record)
    insert_task(store, record)
    return ["OK TASK " + str(record["id"]) + " PENDING"]


def cmd_set(store, args):
    """Assign or reassign a task when skill and capacity permit."""
    if len(args) != 2:
        return ["ERR SYNTAX"]
    task_id = parse_int(args[0], 1, 1000000)
    emp_id = parse_int(args[1], 1, 1000000)
    if task_id is None or emp_id is None:
        return ["ERR ARG"]
    task_index = find_task(store, task_id)
    if task_index < 0:
        return ["ERR NO_TASK"]
    task = store["tasks"][task_index]
    if task["status"] == "done":
        return ["ERR BAD_STATE"]
    emp_index = find_emp(store, emp_id)
    if emp_index < 0:
        return ["ERR NO_EMP"]
    emp = store["emps"][emp_index]
    if emp["skill"] != task["skill"]:
        return ["ERR SKILL"]
    load = emp_load(store, emp_id)
    unchanged = task["status"] == "active" and task["emp"] == emp_id
    if not unchanged and load + task["effort"] > emp["capacity"]:
        return ["ERR CAPACITY"]
    history.record_task_change(store, task)
    task["emp"] = emp_id
    task["status"] = "active"
    return ["OK TASK " + str(task_id) + " EMP " + str(emp_id)]


def cmd_auto(store, args):
    """Place a pending task on the least-loaded eligible employee."""
    task_id, error = parse_task_id(args)
    if error is not None:
        return ["ERR " + error]
    task_index = find_task(store, task_id)
    if task_index < 0:
        return ["ERR NO_TASK"]
    task = store["tasks"][task_index]
    if task["status"] != "pending":
        return ["ERR BAD_STATE"]
    candidates = query.skill_candidates(store, task)
    if len(candidates) == 0:
        return ["ERR NOMATCH"]
    best = candidates[0]
    for emp in candidates[1:]:
        if emp_load(store, emp["id"]) < emp_load(store, best["id"]):
            best = emp
        elif emp_load(store, emp["id"]) == emp_load(store, best["id"]) and emp["id"] < best["id"]:
            best = emp
    history.record_task_change(store, task)
    task["emp"] = best["id"]
    task["status"] = "active"
    return ["OK TASK " + str(task_id) + " EMP " + str(best["id"])]


def cmd_done(store, args):
    """Complete an active task."""
    task_id, error = parse_task_id(args)
    if error is not None:
        return ["ERR " + error]
    task_index = find_task(store, task_id)
    if task_index < 0:
        return ["ERR NO_TASK"]
    task = store["tasks"][task_index]
    if task["status"] != "active":
        return ["ERR BAD_STATE"]
    history.record_task_change(store, task)
    task["status"] = "done"
    return ["OK TASK " + str(task_id) + " DONE"]


def cmd_delete(store, args):
    """Delete a task in any lifecycle state."""
    task_id, error = parse_task_id(args)
    if error is not None:
        return ["ERR " + error]
    task_index = find_task(store, task_id)
    if task_index < 0:
        return ["ERR NO_TASK"]
    task = store["tasks"][task_index]
    history.record_task_delete(store, task)
    remove_task(store, task_id)
    return ["OK DEL " + str(task_id)]
