"""Undo stack recording and inverse state replay."""

import store


def record(st, op, payload):
    st.reverse_cmds.append({"op": op, "data": payload})


def depth(st):
    return len(st.reverse_cmds)


def undo(st):
    if len(st.reverse_cmds) == 0:
        return ""
    entry = st.reverse_cmds.pop()
    op = entry["op"]
    data = entry["data"]
    if op == "ADD":
        st.tasks.pop(data["tid"], None)
    elif op == "DEL":
        restored = store.Task(
            data["tid"],
            data["title"],
            data["priority"],
            data["duration"],
            data["deadline"],
            data["start"],
        )
        st.tasks[restored.tid] = restored
    elif op == "SCHED" or op == "AUTO":
        task = store.find_task(st, data["tid"])
        if task is not None:
            task.start = data["prev"]
    elif op == "HOURS":
        st.open_min = data["open"]
        st.close_min = data["close"]
    elif op == "BREAK":
        index = data["index"]
        if 0 <= index < len(st.breaks):
            del st.breaks[index]
    return op
