"""Core session container, deterministic generator and snapshot helpers."""

MAX_ROLLS = 200
MAX_HISTORY = 128
MODULUS = 2147483647
MULTIPLIER = 48271


def new_state():
    """Create a blank, uninitialized session object."""
    return {
        "ready": False,
        "dice": 0,
        "sides": 0,
        "seed": 0,
        "rng": 1,
        "rolls": [],
        "next_id": 1,
        "history": [],
        "actions": [],
        "undos": 0,
        "action_seq": 0,
    }


def reset_state(st, dice, sides, seed):
    """Initialize the session for a fresh INIT command."""
    st["ready"] = True
    st["dice"] = dice
    st["sides"] = sides
    st["seed"] = seed
    st["rng"] = 1 if seed == 0 else seed
    st["rolls"] = []
    st["next_id"] = 1
    st["history"] = []
    st["actions"] = []
    st["undos"] = 0
    st["action_seq"] = 0


def next_value(st):
    """Advance MINSTD and return one die face in 1..sides."""
    st["rng"] = (st["rng"] * MULTIPLIER) % MODULUS
    return st["rng"] % st["sides"] + 1


def find_roll(st, rid):
    """Locate a roll record by id; returns its index or -1."""
    idx = 0
    while idx < len(st["rolls"]):
        if st["rolls"][idx]["id"] == rid:
            return idx
        idx += 1
    return -1


def clone_state(st):
    """Copy the mutable parts of the session for the undo stack."""
    rolls = []
    for rec in st["rolls"]:
        rolls.append({
            "id": rec["id"],
            "dice": list(rec["dice"]),
            "total": rec["total"],
            "score": rec["score"],
            "kind": rec["kind"],
        })
    return {
        "rolls": rolls,
        "next_id": st["next_id"],
        "rng": st["rng"],
        "action_len": len(st["actions"]),
        "action_seq": st["action_seq"],
    }


def restore_state(st, snap):
    """Replay a snapshot back onto the live session."""
    st["rolls"] = snap["rolls"]
    st["next_id"] = snap["next_id"]
    st["rng"] = snap["rng"]
    st["actions"] = st["actions"][:snap["action_len"]]
    st["action_seq"] = snap["action_seq"]
