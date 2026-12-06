"""Create, update, delete transitions plus inverse replay."""

from parser import check_id, check_title, check_priority, check_slot, parse_int


def do_add(store, hist, args):
    if len(args) != 5:
        return ["ERR ARG"]
    tid = args[0]
    if not check_id(tid) or not check_title(args[1]):
        return ["ERR ARG"]
    prio = parse_int(args[2])
    start = parse_int(args[3])
    dur = parse_int(args[4])
    if prio is None or start is None or dur is None:
        return ["ERR PARSE"]
    if not check_priority(prio) or not check_slot(start, dur):
        return ["ERR RANGE"]
    if store.has(tid):
        return ["ERR DUP"]
    task = {"id": tid, "title": args[1], "priority": prio, "start": start, "duration": dur}
    store.put(task)
    hist.push("ADD", task)
    return ["OK ADD " + tid]


def do_update(store, hist, args):
    if len(args) != 4:
        return ["ERR ARG"]
    tid = args[0]
    if not check_id(tid):
        return ["ERR ARG"]
    prio = parse_int(args[1])
    start = parse_int(args[2])
    dur = parse_int(args[3])
    if prio is None or start is None or dur is None:
        return ["ERR PARSE"]
    if not check_priority(prio) or not check_slot(start, dur):
        return ["ERR RANGE"]
    old = store.get(tid)
    if old is None:
        return ["ERR NOENT"]
    hist.push("UPDATE", old)
    fresh = {"id": tid, "title": old["title"], "priority": prio, "start": start, "duration": dur}
    store.put(fresh)
    return ["OK UPDATE " + tid]


def do_delete(store, hist, args):
    if len(args) != 1:
        return ["ERR ARG"]
    tid = args[0]
    if not check_id(tid):
        return ["ERR ARG"]
    task = store.get(tid)
    if task is None:
        return ["ERR NOENT"]
    hist.push("DEL", task)
    store.remove(tid)
    return ["OK DEL " + tid]


def do_undo(store, hist):
    record = hist.pop()
    if record is None:
        return ["ERR STATE"]
    op = record["op"]
    saved = record["task"]
    if op == "ADD":
        store.remove(saved["id"])
    else:
        store.put(store.clone_task(saved))
    return ["OK UNDO " + saved["id"] + " " + op]
