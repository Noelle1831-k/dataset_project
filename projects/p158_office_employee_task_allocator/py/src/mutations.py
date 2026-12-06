"""State transitions with skill, capacity and progress invariants."""
try:
    from . import parser, store, history
except ImportError:
    import parser
    import store
    import history


def add_emp(st, toks, hist):
    if len(toks) != 4:
        return "ERR PARSE"
    eid = parser.parse_int(toks[0])
    cap = parser.parse_int(toks[3])
    name_ok = parser.is_word(toks[1], 24)
    skills = parser.parse_skills(toks[2])
    if eid is None or cap is None or not name_ok or skills is None:
        return "ERR PARSE"
    if not parser.in_range(eid, 1, 1000000) or not parser.in_range(cap, 1, 10000):
        return "ERR RANGE"
    if store.find_emp(st, eid) is not None:
        return "ERR DUP_EMP"
    if st.emp_count() >= store.MAX_EMPS:
        return "ERR FULL"
    emp = {"id": eid, "name": toks[1], "skills": skills, "cap": cap}
    store.insert_emp(st, emp)
    history.record(hist, {"kind": "EMP", "id": eid})
    return "OK EMP %d %s cap=%d skills=%d" % (eid, toks[1], cap, len(skills))


def add_task(st, toks, hist):
    if len(toks) != 6:
        return "ERR PARSE"
    tid = parser.parse_int(toks[0])
    hours = parser.parse_int(toks[3])
    prio = parser.parse_int(toks[4])
    deadline = parser.parse_int(toks[5])
    ok_title = parser.is_word(toks[1], 32)
    ok_skill = parser.is_word(toks[2], 16)
    if tid is None or hours is None or prio is None or deadline is None:
        return "ERR PARSE"
    if not ok_title or not ok_skill:
        return "ERR PARSE"
    if not parser.in_range(tid, 1, 1000000) or not parser.in_range(hours, 1, 1000):
        return "ERR RANGE"
    if not parser.in_range(prio, 1, 5) or not parser.in_range(deadline, 0, 100000):
        return "ERR RANGE"
    if store.find_task(st, tid) is not None:
        return "ERR DUP_TASK"
    if st.task_count() >= store.MAX_TASKS:
        return "ERR FULL"
    task = {"id": tid, "title": toks[1], "skill": toks[2], "hours": hours,
            "priority": prio, "deadline": deadline, "emp": -1, "pct": 0}
    store.insert_task(st, task)
    history.record(hist, {"kind": "TASK", "id": tid})
    return "OK TASK %d title=%s skill=%s h=%d p=%d d=%d" % (
        tid, toks[1], toks[2], hours, prio, deadline)


def assign(st, toks, hist):
    if len(toks) != 2:
        return "ERR PARSE"
    tid = parser.parse_int(toks[0])
    eid = parser.parse_int(toks[1])
    if tid is None or eid is None:
        return "ERR PARSE"
    task = store.find_task(st, tid)
    if task is None:
        return "ERR NO_TASK"
    emp = store.find_emp(st, eid)
    if emp is None:
        return "ERR NO_EMP"
    if task["pct"] >= 100:
        return "ERR DONE"
    if task["emp"] == eid:
        return "ERR ALREADY"
    if not store.emp_has_skill(emp, task["skill"]):
        return "ERR SKILL"
    load_now = store.emp_load(st, eid)
    if load_now + task["hours"] > emp["cap"]:
        return "ERR CAPACITY"
    prev_emp = task["emp"]
    task["emp"] = eid
    history.record(hist, {"kind": "ASSIGN", "id": tid, "prev_emp": prev_emp})
    after = store.emp_load(st, eid)
    return "OK ASSIGN T%d -> E%d util=%d" % (tid, eid, store.util_bp(after, emp["cap"]))


def move(st, toks, hist):
    if len(toks) != 1:
        return "ERR PARSE"
    tid = parser.parse_int(toks[0])
    if tid is None:
        return "ERR PARSE"
    task = store.find_task(st, tid)
    if task is None:
        return "ERR NO_TASK"
    if task["emp"] < 0:
        return "ERR NOT_ASSIGNED"
    prev_emp = task["emp"]
    task["emp"] = -1
    history.record(hist, {"kind": "MOVE", "id": tid, "prev_emp": prev_emp})
    return "OK MOVE T%d free" % tid


def progress(st, toks, hist):
    if len(toks) != 2:
        return "ERR PARSE"
    tid = parser.parse_int(toks[0])
    pct = parser.parse_int(toks[1])
    if tid is None or pct is None:
        return "ERR PARSE"
    task = store.find_task(st, tid)
    if task is None:
        return "ERR NO_TASK"
    if not parser.in_range(pct, 0, 100):
        return "ERR RANGE"
    if task["emp"] < 0:
        return "ERR NOT_ASSIGNED"
    if pct <= task["pct"]:
        return "ERR STATE"
    prev_pct = task["pct"]
    task["pct"] = pct
    history.record(hist, {"kind": "PROG", "id": tid, "prev_pct": prev_pct})
    return "OK PROG T%d pct=%d state=%s" % (tid, pct, store.task_state(task))
