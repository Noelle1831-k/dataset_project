"""Read-side queries: single lookup, filtered listing and ledger views."""

from parser import parse_int, parse_filter, valid_emp, KINDS, STATUSES


def format_req(row):
    """Canonical REQ row shared by every listing command."""
    return "REQ %d %s %d %d %s %s %d" % (
        row.id, row.emp, row.days, row.start, row.kind, row.status, row.priority)


def matches_filter(row, wanted_status, wanted_kind):
    """Predicate used by LIST: None means the wildcard filter."""
    if wanted_status is not None and row.status != wanted_status:
        return False
    if wanted_kind is not None and row.kind != wanted_kind:
        return False
    return True


def collect_rows(store, wanted_status, wanted_kind):
    """Ascending-id scan that applies both optional predicates."""
    rows = []
    for row in store.requests:
        if matches_filter(row, wanted_status, wanted_kind):
            rows.append(row)
    return rows


def ledger_view(store, emp):
    """Return (limit, used, available) for a known employee row."""
    ledger = store.find_emp(emp)
    if ledger is None:
        return None
    used = ledger.used
    if used < 0:
        used = 0
    available = ledger.limit - used
    if available < 0:
        available = 0
    return (ledger.limit, used, available)


def cmd_get(store, tokens):
    """GET id -> one canonical request row."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    return [format_req(row)]


def cmd_list(store, tokens):
    """LIST [status] [kind] -> wildcard filters, ascending id order."""
    if len(tokens) > 3:
        return ["ERR SYNTAX"]
    wanted_status = None
    wanted_kind = None
    if len(tokens) >= 2:
        wanted_status = parse_filter(tokens[1], STATUSES)
        if wanted_status is False:
            return ["ERR ARG"]
    if len(tokens) == 3:
        wanted_kind = parse_filter(tokens[2], KINDS)
        if wanted_kind is False:
            return ["ERR ARG"]
    rows = collect_rows(store, wanted_status, wanted_kind)
    lines = ["LIST %d" % len(rows)]
    for row in rows:
        lines.append(format_req(row))
    return lines


def cmd_status(store, tokens):
    """STATUS id -> request state plus that employee allowance snapshot."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    rid = parse_int(tokens[1], 1, 999999)
    if rid is None:
        return ["ERR ARG"]
    row = store.find_req(rid)
    if row is None:
        return ["ERR NOTFOUND"]
    view = ledger_view(store, row.emp)
    used = view[1] if view is not None else 0
    avail = view[2] if view is not None else 0
    return ["STATUS %d %s %s %d %d" % (rid, row.status, row.emp, used, avail)]


def cmd_balance(store, tokens):
    """BALANCE emp -> known ledger only, unknown handles are NOTFOUND."""
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    emp = tokens[1]
    if not valid_emp(emp):
        return ["ERR ARG"]
    view = ledger_view(store, emp)
    if view is None:
        return ["ERR NOTFOUND"]
    return ["BALANCE %s %d %d %d" % (emp, view[0], view[1], view[2])]
