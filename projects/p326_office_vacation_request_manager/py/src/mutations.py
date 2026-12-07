"""State transitions for requests, approvals and allowance limits."""

from parser import parse_int, parse_kind, valid_emp
from store import Request
import history


def read_fields(tokens, pos):
    """Validate days/start/kind/priority starting at pos."""
    days = parse_int(tokens[pos], 1, 60)
    start = parse_int(tokens[pos + 1], 1, 365)
    kind = parse_kind(tokens[pos + 2])
    prio = parse_int(tokens[pos + 3], 1, 9)
    if days is None or start is None or kind is None or prio is None:
        return None
    if start + days - 1 > 365:
        return None
    return (days, start, kind, prio)


def overlaps(store, emp, start, days, skip_id):
    """Reject a second approved block that touches the same employee days."""
    end = start + days - 1
    for row in store.requests:
        if row.emp != emp or row.status != "APPROVED":
            continue
        if row.id == skip_id:
            continue
        if start <= row.end_day() and row.start <= end:
            return True
    return False


def cmd_add(store, hist, tokens):
    """ADD emp days start kind priority -> assign the next sequential id."""
    if len(tokens) != 6:
        return ["ERR SYNTAX"]
    emp = tokens[1]
    if not valid_emp(emp):
        return ["ERR ARG"]
    fields = read_fields(tokens, 2)
    if fields is None:
        return ["ERR ARG"]
    ledger = store.ensure_emp(emp)
    if ledger is None or store.next_id > 999999:
        return ["ERR LIMIT"]
    days, start, kind, prio = fields
    row = Request(store.next_id, emp, days, start, kind, prio)
    if not store.insert_req(row):
        return ["ERR LIMIT"]
    store.next_id += 1
    hist.push(history.Entry("ADD", row=row.snapshot()))
    return ["OK ADD %d PENDING" % row.id]


def cmd_update(store, hist, tokens):
    """UPDATE id days start kind priority -> only pending rows are editable."""
    if len(tokens) != 6:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    fields = read_fields(tokens, 2)
    if fields is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    if row.status != "PENDING":
        return ["ERR STATE"]
    hist.push(history.Entry("UPDATE", row=row.snapshot()))
    row.days, row.start, row.kind, row.priority = fields
    return ["OK UPDATE %d" % rid]


def cmd_del(store, hist, tokens):
    """DEL id -> remove a row and refund approved days to the ledger."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    hist.push(history.Entry("DEL", row=row.snapshot()))
    if row.status == "APPROVED":
        ledger = store.find_emp(row.emp)
        if ledger is not None:
            ledger.used -= row.days
            if ledger.used < 0:
                ledger.used = 0
    store.remove_req(rid)
    return ["OK DEL %d" % rid]


def cmd_approve(store, hist, tokens):
    """APPROVE id -> pending, within allowance and free of overlaps."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    if row.status != "PENDING":
        return ["ERR STATE"]
    ledger = store.ensure_emp(row.emp)
    if ledger is None:
        return ["ERR LIMIT"]
    if ledger.used + row.days > ledger.limit:
        return ["ERR BALANCE"]
    if overlaps(store, row.emp, row.start, row.days, row.id):
        return ["ERR OVERLAP"]
    hist.push(history.Entry("APPROVE", row=row.snapshot()))
    row.status = "APPROVED"
    ledger.used += row.days
    return ["OK APPROVE %d %d" % (rid, ledger.used)]


def cmd_reject(store, hist, tokens):
    """REJECT id -> pending rows only, no ledger movement."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    if row.status != "PENDING":
        return ["ERR STATE"]
    hist.push(history.Entry("REJECT", row=row.snapshot()))
    row.status = "REJECTED"
    return ["OK REJECT %d" % rid]


def cmd_setlimit(store, hist, tokens):
    """SETLIMIT emp limit -> create or resize the allowance ledger."""
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    emp = tokens[1]
    limit = parse_int(tokens[2], 1, 60)
    if not valid_emp(emp) or limit is None:
        return ["ERR ARG"]
    ledger = store.ensure_emp(emp)
    if ledger is None:
        return ["ERR LIMIT"]
    hist.push(history.Entry("LIMIT", emp=emp, old_limit=ledger.limit))
    ledger.limit = limit
    return ["OK LIMIT %s %d" % (emp, limit)]
