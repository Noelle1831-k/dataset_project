"""Deep-copy snapshot stack used by the UNDO command."""

import parser

HISTORY_CAP = 200


def clone_ship(ship):
    return {
        "id": ship["id"],
        "fuel": ship["fuel"],
        "hull": ship["hull"],
        "pos": ship["pos"],
        "science": ship["science"],
        "scans": ship["scans"],
        "status": ship["status"],
        "visited": list(ship["visited"]),
        "scanned": list(ship["scanned"]),
    }


def clone_store(src):
    fleet = []
    for ship in src["ships"]:
        fleet.append(clone_ship(ship))
    return {"ships": fleet}


def push(history, current):
    history.append(clone_store(current))
    if len(history) > HISTORY_CAP:
        history.pop(0)


def depth(history):
    return len(history)


def restore(store, snapshot):
    store["ships"] = [clone_ship(ship) for ship in snapshot["ships"]]


def op_undo(current, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    count = parser.parse_range(args[0], 1, HISTORY_CAP)
    if count is None:
        return "ERR ARG"
    if not history:
        return "ERR NO_HISTORY"
    applied = 0
    while applied < count and depth(history) > 0:
        snapshot = history.pop()
        restore(current, snapshot)
        applied += 1
    return "UNDO %d depth=%d" % (applied, len(history))
