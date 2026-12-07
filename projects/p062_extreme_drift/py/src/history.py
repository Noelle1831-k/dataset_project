import store


def record(session, action):
    session["history"].append(action)


def clear(session):
    session["history"].clear()


def undo(session, steps):
    available = len(session["history"])
    count = steps
    if count > available:
        count = available
    index = 0
    while index < count:
        action = session["history"].pop()
        kind = action["type"]
        if kind == "ADD":
            store.remove_car(session, action["id"])
        elif kind == "TUNE":
            store.put_car(session, action["old"])
        elif kind == "DEL":
            store.restore_car(session, action["car"], action["runs"])
        elif kind == "RUN":
            store.remove_run(session, action["run_id"])
        index += 1
    return count
