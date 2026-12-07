"""LIFO undo journal storing inverse images of every mutating command."""

HISTORY_CAP = 200


class Entry:
    """One reversible action: either a request snapshot or a limit delta."""

    def __init__(self, action, row=None, emp=None, old_limit=0):
        self.action = action
        self.row = row
        self.emp = emp
        self.old_limit = old_limit


class History:
    """Bounded stack; the oldest record is dropped once the cap is hit."""

    def __init__(self):
        self.entries = []
        self.seq = 0

    def push(self, entry):
        if len(self.entries) >= HISTORY_CAP:
            self.entries.pop(0)
        self.entries.append(entry)
        self.seq += 1

    def size(self):
        return len(self.entries)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()


def restore_fields(row, snap):
    """Copy the editable request columns from a stored snapshot."""
    row.days = snap.days
    row.start = snap.start
    row.kind = snap.kind
    row.priority = snap.priority
    row.status = snap.status


def refund(store, emp, days):
    """Remove approved days from a ledger without going negative."""
    ledger = store.find_emp(emp)
    if ledger is None:
        return
    ledger.used -= days
    if ledger.used < 0:
        ledger.used = 0


def apply_undo(store, hist):
    """Invert the newest journal entry and return the reply lines."""
    entry = hist.pop()
    if entry is None:
        return ["ERR EMPTY"]
    action = entry.action
    rid = entry.row.id if entry.row is not None else 0
    if action == "ADD":
        store.remove_req(rid)
    elif action == "UPDATE":
        row = store.find_req(rid)
        if row is not None:
            restore_fields(row, entry.row)
    elif action == "DEL":
        store.insert_req(entry.row.snapshot())
        if entry.row.status == "APPROVED":
            ledger = store.ensure_emp(entry.row.emp)
            if ledger is not None:
                ledger.used += entry.row.days
    elif action == "APPROVE":
        row = store.find_req(rid)
        if row is not None:
            row.status = "PENDING"
            refund(store, row.emp, row.days)
    elif action == "REJECT":
        row = store.find_req(rid)
        if row is not None:
            row.status = "PENDING"
    elif action == "LIMIT":
        ledger = store.find_emp(entry.emp)
        if ledger is not None:
            ledger.limit = entry.old_limit
        rid = 0
    return ["OK UNDO %s %d" % (action, rid)]


def cmd_history(store, hist, tokens):
    """HISTORY -> dump the surviving journal in chronological order."""
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    lines = ["HISTORY %d" % hist.size()]
    for idx, entry in enumerate(hist.entries):
        rid = entry.row.id if entry.row is not None else 0
        lines.append("H %d %s %d" % (idx + 1, entry.action, rid))
    return lines
