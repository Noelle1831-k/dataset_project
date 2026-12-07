"""State transitions: create, revise, delete and the day-by-day scheduler."""

import store
import history
import ranking
import parser


def add_task(state, stack, args):
    """ADD <id> <prio> <minutes> <deadline> <tag>."""
    if len(args) != 5:
        return ["ERR ARGS"]
    task_id, prio_s, min_s, dl_s, tag = args
    if not parser.is_id(task_id):
        return ["ERR ID"]
    prio, ok = parser.parse_int(prio_s, 1, 5)
    if not ok:
        return ["ERR PRIO"]
    minutes, ok = parser.parse_int(min_s, 1, 1440)
    if not ok:
        return ["ERR MINUTES"]
    deadline, ok = parser.parse_int(dl_s, 1, 365)
    if not ok:
        return ["ERR DEADLINE"]
    if not parser.is_tag(tag):
        return ["ERR TAG"]
    if store.find_task(state, task_id) is not None:
        return ["ERR DUP_ID"]
    history.push(stack, state, "ADD")
    state["tasks"].append(store.make_task(task_id, prio, minutes, deadline, tag))
    return ["OK ADD " + task_id]


def update_task(state, stack, args):
    """UPDATE <id> <prio> <minutes> <deadline>; revives a spent task."""
    if len(args) != 4:
        return ["ERR ARGS"]
    task_id, prio_s, min_s, dl_s = args
    if not parser.is_id(task_id):
        return ["ERR ID"]
    prio, ok = parser.parse_int(prio_s, 1, 5)
    if not ok:
        return ["ERR PRIO"]
    minutes, ok = parser.parse_int(min_s, 1, 1440)
    if not ok:
        return ["ERR MINUTES"]
    deadline, ok = parser.parse_int(dl_s, 1, 365)
    if not ok:
        return ["ERR DEADLINE"]
    task = store.find_task(state, task_id)
    if task is None:
        return ["ERR NO_ID"]
    history.push(stack, state, "UPDATE")
    task["prio"] = prio
    task["minutes"] = minutes
    task["deadline"] = deadline
    task["spent"] = 0
    task["rem"] = minutes
    task["state"] = store.ACTIVE
    return ["OK UPDATE " + task_id]


def delete_task(state, stack, args):
    """DEL <id>."""
    if len(args) != 1:
        return ["ERR ARGS"]
    task_id = args[0]
    if not parser.is_id(task_id):
        return ["ERR ID"]
    index = -1
    for i in range(len(state["tasks"])):
        if state["tasks"][i]["id"] == task_id:
            index = i
            break
    if index < 0:
        return ["ERR NO_ID"]
    history.push(stack, state, "DEL")
    state["tasks"].pop(index)
    return ["OK DEL " + task_id]


def simulate_day(state):
    """One greedy day: priority-first, shortest-remaining, then id."""
    cands = ranking.order_active(state)
    avail = state["capacity"]
    alloc = 0
    done = 0
    gain = 0
    head = 0
    while avail > 0 and head < len(cands):
        task = cands[head]
        take = task["rem"] if task["rem"] < avail else avail
        task["rem"] -= take
        task["spent"] += take
        gain += take * task["prio"]
        avail -= take
        alloc += take
        if task["rem"] == 0:
            task["state"] = store.DONE
            done += 1
            gain += 200
            head += 1
    return (alloc, done, gain)


def step_days(state, stack, args):
    """STEP <days> — replay the scheduler; overdue tasks cost 300 points."""
    if len(args) != 1:
        return ["ERR ARGS"]
    days, ok = parser.parse_int(args[0], 1, 365)
    if not ok:
        return ["ERR DAYS"]
    history.push(stack, state, "STEP")
    total_alloc = 0
    total_done = 0
    total_late = 0
    for _ in range(days):
        alloc, done, gain = simulate_day(state)
        total_alloc += alloc
        total_done += done
        for task in state["tasks"]:
            if task["state"] == store.ACTIVE and task["deadline"] <= state["day"]:
                task["state"] = store.MISSED
                total_late += 1
                gain -= 300
        state["score"] += gain
        state["used"] = alloc
        state["day"] += 1
    return ["OK STEP %d %d %d %d %d" % (days, total_alloc, total_done, total_late, state["score"])]
