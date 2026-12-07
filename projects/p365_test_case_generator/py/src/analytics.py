"""Aggregate statistics and CSV/JSON export formatting."""
from parser import kind_name
from ranking import sort_cases, id_num


def median_weight(cases):
    if not cases:
        return 0
    weights = []
    for c in cases:
        weights.append(c.weight)
    weights.sort()
    n = len(weights)
    if n % 2 == 1:
        return weights[n // 2]
    return (weights[n // 2 - 1] + weights[n // 2]) // 2


def op_stats(store, tok):
    if len(tok) != 2:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    counts = [0, 0, 0, 0]
    sumw = 0
    for c in suite.cases:
        counts[c.kind] += 1
        sumw += c.weight
    n = len(suite.cases)
    mean = sumw // n if n > 0 else 0
    present = 0
    for v in counts:
        if v > 0:
            present += 1
    out = "STATS " + suite.name + " " + str(n) + " " + str(sumw) + " " + str(mean)
    out += " " + str(median_weight(suite.cases)) + " " + str(counts[0]) + " " + str(counts[1])
    out += " " + str(counts[2]) + " " + str(counts[3]) + " " + str(present * 2500)
    return out


def csv_line(c):
    parts = " ".join(str(v) for v in c.args)
    return c.cid + "," + kind_name(c.kind) + "," + str(c.weight) + "," + parts + "," + str(c.expected)


def json_line(c):
    nums = ",".join(str(v) for v in c.args)
    return '{"id":"' + c.cid + '","kind":"' + kind_name(c.kind) + '","weight":' + str(c.weight) + ',"args":[' + nums + '],"expected":' + str(c.expected) + "}"


def op_export(store, tok):
    if len(tok) != 3:
        return "ERR ARG"
    suite = store.find(tok[0])
    if suite is None:
        return "ERR SUITE"
    mode = tok[2]
    if mode != "CSV" and mode != "JSON":
        return "ERR MODE"
    rows = sort_cases(suite.cases, -1, 0)
    lines = ["BEGIN " + mode + " " + suite.name]
    for c in rows:
        if mode == "CSV":
            lines.append(csv_line(c))
        else:
            lines.append(json_line(c))
    lines.append("END " + mode + " " + str(len(rows)))
    return "\n".join(lines)
