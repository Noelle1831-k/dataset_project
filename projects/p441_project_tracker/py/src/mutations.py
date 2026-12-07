"""State transitions for tasks with validation and undo recording."""

import history
import parser
import store

ACT_LIMIT = 1000000
EST_LIMIT = 1000000


def err(code):
    return "ERR " + code


def cmd_add(toks):
    if len(toks) != 6:
        return err("ARG")
    tid = toks[1]
    project = toks[2]
    if not parser.valid_id(tid):
        return err("ARG")
    if not parser.valid_project(project):
        return err("ARG")
    pri = parser.parse_range(toks[3], 1, 5)
    if pri is None:
        return err("RANGE")
    est = parser.parse_range(toks[4], 0, EST_LIMIT)
    if est is None:
        return err("RANGE")
    assignee = toks[5]
    if not parser.valid_assignee(assignee):
        return err("ARG")
    if store.find_index(tid) >= 0:
        return err("DUP")
    rec = store.new_task(tid, project, pri, est, assignee)
    if not store.insert_task(rec):
        return err("CAP")
    history.record("ADD", None, tid)
    return "OK ADD " + tid


def cmd_set(toks):
    if len(toks) != 3:
        return err("ARG")
    tid = toks[1]
    status = toks[2]
    if not parser.valid_id(tid) or not parser.valid_status(status):
        return err("ARG")
    task = store.find(tid)
    if task is None:
        return err("NOTFOUND")
    cur = task["status"]
    forward = (cur == "TODO" and status == "DOING") or (cur == "DOING" and status == "DONE")
    if not forward:
        return err("STATE")
    history.record("SET", task, tid)
    task["status"] = status
    task["revs"] = task["revs"] + 1
    return "OK SET " + tid + " " + status


def cmd_assign(toks):
    if len(toks) != 3:
        return err("ARG")
    tid = toks[1]
    who = toks[2]
    if not parser.valid_id(tid) or not parser.valid_assignee(who):
        return err("ARG")
    task = store.find(tid)
    if task is None:
        return err("NOTFOUND")
    if task["assignee"] == who:
        return err("STATE")
    history.record("ASSIGN", task, tid)
    task["assignee"] = who
    task["revs"] = task["revs"] + 1
    return "OK ASSIGN " + tid + " " + who


def cmd_log(toks):
    if len(toks) != 3:
        return err("ARG")
    tid = toks[1]
    if not parser.valid_id(tid):
        return err("ARG")
    ms = parser.parse_range(toks[2], 1, ACT_LIMIT)
    if ms is None:
        return err("RANGE")
    task = store.find(tid)
    if task is None:
        return err("NOTFOUND")
    if task["status"] == "TODO":
        return err("STATE")
    new_act = task["act"] + ms
    if new_act > ACT_LIMIT:
        return err("RANGE")
    history.record("LOG", task, tid)
    task["act"] = new_act
    return "OK LOG " + tid + " " + str(new_act)


def cmd_del(toks):
    if len(toks) != 2:
        return err("ARG")
    tid = toks[1]
    if not parser.valid_id(tid):
        return err("ARG")
    task = store.find(tid)
    if task is None:
        return err("NOTFOUND")
    history.record("DEL", task, tid)
    store.remove_by_id(tid)
    return "OK DEL " + tid + " " + str(store.total_tasks())


def cmd_undo(toks):
    if len(toks) > 2:
        return err("ARG")
    n = 1
    if len(toks) == 2:
        n = parser.parse_range(toks[1], 1, 1000)
        if n is None:
            return err("RANGE")
    result = history.undo(n)
    if result is None:
        return err("EMPTY")
    applied, remaining = result
    return "OK UNDO " + str(applied) + " " + str(remaining)
