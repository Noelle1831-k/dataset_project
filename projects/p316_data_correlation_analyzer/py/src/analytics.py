"""Exact integer Pearson correlation, matrix and aggregate report builders."""

from parser import is_name


def isqrt(number):
    if number <= 0:
        return 0
    current = number
    nxt = (current + 1) // 2
    while nxt < current:
        current = nxt
        nxt = (current + number // current) // 2
    return current


def direction(rbp):
    if rbp > 0:
        return "pos"
    if rbp < 0:
        return "neg"
    return "zero"


def strength(rbp):
    magnitude = abs(rbp)
    if magnitude >= 9000:
        return "strong"
    if magnitude >= 7000:
        return "moderate"
    if magnitude >= 4000:
        return "weak"
    return "none"


def correlation(first, second):
    table = second.value_map()
    n = 0
    sx = 0
    sy = 0
    sxy = 0
    sxx = 0
    syy = 0
    for pair in first.samples:
        other = table.get(pair[0])
        if other is None:
            continue
        x = pair[1]
        y = other
        n += 1
        sx += x
        sy += y
        sxy += x * y
        sxx += x * x
        syy += y * y
    if n < 2:
        return 0, n
    varx = n * sxx - sx * sx
    vary = n * syy - sy * sy
    if varx <= 0 or vary <= 0:
        return 0, n
    cov = n * sxy - sx * sy
    scale = isqrt(varx) * isqrt(vary)
    if scale == 0:
        return 0, n
    magnitude = abs(cov) * 10000
    rounded = (2 * magnitude + scale) // (2 * scale)
    if rounded > 10000:
        rounded = 10000
    if cov < 0:
        rounded = -rounded
    return rounded, n


def command_corr(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    if not is_name(args[0]) or not is_name(args[1]):
        return ["ERR NAME"]
    first = store.lookup(args[0])
    second = store.lookup(args[1])
    if first is None or second is None:
        return ["ERR NOENT"]
    rbp, pairs = correlation(first, second)
    if pairs < 3:
        return ["ERR FEW"]
    line = "CORR " + first.name + " " + second.name + " " + str(rbp) + " " + \
           str(pairs) + " " + direction(rbp) + " " + strength(rbp)
    return [line]


def command_stats(store):
    ordered = store.ordered()
    pairs = 0
    best = None
    best_abs = -1
    for i in range(len(ordered)):
        for j in range(i + 1, len(ordered)):
            rbp, count = correlation(ordered[i], ordered[j])
            pairs += count
            if count < 3:
                continue
            score = abs(rbp)
            tag = ordered[i].name + ":" + ordered[j].name
            if score > best_abs or (score == best_abs and best is not None
                                    and tag < best[0]):
                best_abs = score
                best = (tag, rbp)
    head = "STATS vars=" + str(len(store.variables)) + " samples=" + \
           str(store.total_samples()) + " pairs=" + str(pairs)
    if best is None:
        return [head + " best=none"]
    return [head + " best=" + best[0] + ":" + str(best[1])]


def command_matrix(store):
    ordered = store.ordered()
    lines = ["MATRIX " + str(len(ordered))]
    for row in ordered:
        cells = [row.name]
        for col in ordered:
            rbp, count = correlation(row, col)
            cells.append("10000" if row.name == col.name and count >= 3 else str(rbp))
        lines.append("MAT " + " ".join(cells))
    return lines
