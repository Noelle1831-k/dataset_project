"""Entity containers, indexing and deep state cloning."""

MAX_SNIPERS = 24
MAX_TARGETS = 32

RIFLE_PREP = {"M24": 2, "AWM": 3, "SR25": 1}
RIFLE_ACC = {"M24": 10, "AWM": 18, "SR25": 4}


def new_state():
    """Fresh empty world with an IDLE mission."""
    return {
        "mission": "",
        "difficulty": 0,
        "tick_limit": 0,
        "tick": 0,
        "alert": 0,
        "status": "IDLE",
        "snipers": [],
        "targets": [],
    }


def make_sniper(sid, skill, rifle, x, y):
    """Build a sniper record; ammo is derived from skill."""
    return {
        "id": sid,
        "skill": skill,
        "rifle": rifle,
        "x": x,
        "y": y,
        "ammo": 5 + skill // 20,
        "kills": 0,
        "misses": 0,
        "score": 0,
        "status": "READY",
        "planned": False,
        "target": "",
        "approach": "",
        "prep": 0,
    }


def make_target(tid, x, y, value, armor):
    """Build a high value target record."""
    return {
        "id": tid,
        "x": x,
        "y": y,
        "value": value,
        "armor": armor,
        "state": "ACTIVE",
    }


def find_sniper(state, sid):
    """Linear index lookup; returns the record or None."""
    for s in state["snipers"]:
        if s["id"] == sid:
            return s
    return None


def find_target(state, tid):
    """Linear index lookup over the target table."""
    for t in state["targets"]:
        if t["id"] == tid:
            return t
    return None


def add_sniper(state, record):
    """Append when capacity allows."""
    if len(state["snipers"]) >= MAX_SNIPERS:
        return False
    state["snipers"].append(record)
    return True


def add_target(state, record):
    """Append when capacity allows."""
    if len(state["targets"]) >= MAX_TARGETS:
        return False
    state["targets"].append(record)
    return True


def clone_record(rec):
    """Shallow copy of a flat record dictionary."""
    out = {}
    for key in rec:
        out[key] = rec[key]
    return out


def clone_state(state):
    """Deep enough copy to serve as an undo snapshot."""
    copy = {}
    for key in state:
        if key == "snipers" or key == "targets":
            rows = []
            for rec in state[key]:
                rows.append(clone_record(rec))
            copy[key] = rows
        else:
            copy[key] = state[key]
    return copy


def count_targets(state, wanted):
    """Count targets in a given lifecycle state."""
    total = 0
    for t in state["targets"]:
        if t["state"] == wanted:
            total += 1
    return total
