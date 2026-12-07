"""Read-only scans: listings, filtered searches and range predicates."""

from parser import Err, arg_int, in_range, need, sku_arg


def emp_line(rec):
    """Render one employee record in the canonical protocol shape."""
    return "EMP %d %s %d %d" % (rec["id"], rec["name"], rec["skill"], rec["salary"])


def query(state, toks):
    """Dispatch a QUERY subcommand and return its output lines."""
    if len(toks) < 2:
        raise Err("SYNTAX")
    sub = toks[1].upper()
    if sub == "EMP":
        need(toks, 2)
        return list_employees(state)
    if sub == "INV":
        need(toks, 2)
        return list_inventory(state)
    if sub == "SKU":
        need(toks, 3)
        return show_sku(state, toks)
    if sub == "EMPMIN":
        need(toks, 3)
        return strong_employees(state, toks)
    if sub == "LOWSTOCK":
        need(toks, 3)
        return low_stock(state, toks)
    raise Err("UNKNOWN")


def list_employees(state):
    """All employees in ascending id order followed by a count terminator."""
    out = []
    for emp_id in state.emp_ids():
        out.append(emp_line(state.employees[emp_id]))
    out.append("END %d" % len(out))
    return out


def list_inventory(state):
    """All SKUs in ascending key order with their current average unit cost."""
    out = []
    for key in state.sku_keys():
        rec = state.skus[key]
        avg = 0
        if rec["qty"] > 0:
            avg = rec["basis"] // rec["qty"]
        out.append("INV %s %d %d %d" % (key, rec["qty"], rec["price"], avg))
    out.append("END %d" % len(out))
    return out


def show_sku(state, toks):
    """Inspect a single SKU including its raw remaining cost basis."""
    key = sku_arg(toks[2])
    if key not in state.skus:
        raise Err("NOT_FOUND")
    rec = state.skus[key]
    avg = 0
    if rec["qty"] > 0:
        avg = rec["basis"] // rec["qty"]
    return ["SKU %s %d %d %d %d" % (key, rec["qty"], rec["price"], avg, rec["basis"])]


def strong_employees(state, toks):
    """Predicate scan: employees at or above a skill floor, best first."""
    floor = in_range(arg_int(toks, 2), 0, 100)
    rows = []
    for emp_id in state.emp_ids():
        rec = state.employees[emp_id]
        if rec["skill"] < floor:
            continue
        rows.append(rec)
    rows.sort(key=lambda rec: (-rec["skill"], rec["id"]))
    out = []
    for rec in rows:
        out.append(emp_line(rec))
    out.append("END %d" % len(out))
    return out


def low_stock(state, toks):
    """Range predicate: SKUs whose remaining units are at most the threshold."""
    limit = in_range(arg_int(toks, 2), 0, 100000)
    rows = []
    for key in state.sku_keys():
        rec = state.skus[key]
        if rec["qty"] > limit:
            continue
        rows.append((rec["qty"], key))
    rows.sort()
    out = []
    for qty, key in rows:
        out.append("LOW %s %d" % (key, qty))
    out.append("END %d" % len(out))
    return out
