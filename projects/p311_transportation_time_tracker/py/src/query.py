def matches(rec, mode):
    if mode == "ALL":
        return True
    return rec["mode"] == mode


def select(records, mode):
    out = []
    for rec in records:
        if matches(rec, mode):
            out.append(rec)
    return out


def select_ids(records, wanted):
    out = []
    for rec in records:
        if rec["id"] in wanted:
            out.append(rec)
    return out


def count_mode(records, mode):
    total = 0
    for rec in records:
        if matches(rec, mode):
            total += 1
    return total
