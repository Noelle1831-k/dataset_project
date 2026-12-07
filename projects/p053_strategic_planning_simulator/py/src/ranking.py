"""Deterministic multi-key ranking with explicit tie-breaking."""


def rank_key(unit):
    return (-unit.power, unit.cost, unit.uid)


def build_ranking(units):
    rows = []
    for unit in units:
        if unit.status == "ACTIVE":
            rows.append(unit)
    rows.sort(key=rank_key)
    return rows


def top_k(units, k):
    rows = build_ranking(units)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    out = []
    pos = 1
    while pos <= limit:
        out.append((pos, rows[pos - 1]))
        pos += 1
    return out


def best_power(units):
    best = 0
    seen = False
    for unit in units:
        if unit.status != "ACTIVE":
            continue
        if not seen:
            best = unit.power
            seen = True
        elif unit.power > best:
            best = unit.power
    return best


def op_top(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    k = _int(args[0])
    if k is None:
        return ["ERR ARG"]
    if k < 1 or k > 1000:
        return ["ERR RANGE"]
    rows = [store.units[uid] for uid in store.ids()]
    picked = top_k(rows, k)
    if not picked:
        return ["EMPTY"]
    lines = []
    for pos, unit in picked:
        lines.append("RANK %d %s %d" % (pos, unit.uid, unit.power))
    return lines


def _int(text):
    if not text:
        return None
    start = 1 if text[0] == "-" else 0
    if len(text) == start:
        return None
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return None
    return int(text)
