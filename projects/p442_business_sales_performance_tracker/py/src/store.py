"""In-memory entity containers, caps, and indexed lookups."""

MAX_SALES = 1000
MAX_GOALS = 128


def create_store():
    """Build the empty ledger plus monotonic action sequence counter."""
    return {"sales": {}, "goals": {}, "seq": 0, "history": []}


def make_sale(sid, rep, region, amount, units, month):
    """Assemble the canonical sale row dictionary."""
    return {
        "id": sid,
        "rep": rep,
        "region": region,
        "amount": amount,
        "units": units,
        "month": month,
    }


def sale_count(store):
    """Currently active sale count."""
    return len(store["sales"])


def lookup(store, sid):
    """Return the active sale for an id, or None."""
    return store["sales"].get(sid)


def insert_sale(store, rec):
    """Insert a sale after caller-side uniqueness/capacity checks."""
    store["sales"][rec["id"]] = rec
    return rec


def erase_sale(store, sid):
    """Remove a sale, returning the row when present."""
    return store["sales"].pop(sid, None)


def list_sales(store):
    """Snapshot of all active rows in storage order (callers sort)."""
    return list(store["sales"].values())


def get_goal(store, rep):
    """Target cents for a rep, or None when no goal was set."""
    return store["goals"].get(rep)


def has_goal(store, rep):
    """True when a target exists for the rep."""
    return rep in store["goals"]


def set_goal(store, rep, target):
    """Insert or replace a rep goal."""
    store["goals"][rep] = target


def drop_goal(store, rep):
    """Delete a rep goal if present."""
    store["goals"].pop(rep, None)


def next_seq(store):
    """Advance the action sequence and return its new value."""
    store["seq"] += 1
    return store["seq"]


def clone_sale(rec):
    """Shallow copy used by undo snapshots."""
    if rec is None:
        return None
    return dict(rec)
