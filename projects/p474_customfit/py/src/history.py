"""Mutation journal with inverse operations for deterministic undo."""

PROFILE = "PROFILE"
ADD = "ADD"
LOG = "LOG"


def record_profile(store, uid, existed, old_profile):
    store.history.append(
        {
            "kind": PROFILE,
            "uid": uid,
            "existed": existed,
            "old": dict(old_profile) if old_profile is not None else None,
        }
    )


def record_add(store, eid):
    store.history.append({"kind": ADD, "eid": eid})


def record_log(store, log):
    store.history.append({"kind": LOG, "log": dict(log)})


def undo_last(store):
    if len(store.history) == 0:
        return None, "NO_HISTORY"
    entry = store.history.pop()
    kind = entry["kind"]
    if kind == PROFILE:
        uid = entry["uid"]
        if entry["existed"]:
            store.profiles[uid] = dict(entry["old"])
        elif uid in store.profiles:
            del store.profiles[uid]
        return kind, None
    if kind == ADD:
        eid = entry["eid"]
        if eid in store.exercises:
            del store.exercises[eid]
        return kind, None
    if kind == LOG:
        wanted = entry["log"]
        index = len(store.logs) - 1
        while index >= 0:
            entry_log = store.logs[index]
            if (
                entry_log["uid"] == wanted["uid"]
                and entry_log["eid"] == wanted["eid"]
                and entry_log["day"] == wanted["day"]
                and entry_log["minutes"] == wanted["minutes"]
            ):
                del store.logs[index]
                break
            index -= 1
        return kind, None
    return None, "NO_HISTORY"


def history_size(store):
    return len(store.history)
