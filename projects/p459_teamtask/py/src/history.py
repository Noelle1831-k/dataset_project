try:
    from .store import copy_member, copy_task
except ImportError:
    from store import copy_member, copy_task


def record(store, kind, ident, prev_task=None):
    entry = {
        "kind": kind,
        "id": ident,
        "prev": copy_task(prev_task),
    }
    store["history"].append(entry)


def depth(store):
    return len(store["history"])


def undo(store):
    entries = store["history"]
    if not entries:
        return "ERR EMPTY"
    entry = entries.pop()
    kind = entry["kind"]
    ident = entry["id"]
    prev = entry["prev"]
    if kind == "TASK_ADD":
        store["tasks"].pop(ident, None)
    elif kind == "MEMBER_ADD":
        store["members"].pop(ident, None)
    elif kind == "MEMBER_DEL":
        store["members"][ident] = copy_member(prev)
    elif kind == "TASK_DEL" or kind == "ASSIGN" or kind == "LOG" or kind == "STATUS":
        store["tasks"][ident] = copy_task(prev)
    return "OK UNDO " + str(depth(store))
