"""Predicate scanning, Pearson correlation and ranked pair search."""
from lexer import LexError
from domain import magnitude, classify


def isqrt(value):
    """Floor integer square root via Newton descent, parity across languages."""
    if value <= 0:
        return 0
    if value < 4:
        return 1
    guess = value // 2
    while True:
        nxt = (guess + value // guess) // 2
        if nxt >= guess:
            break
        guess = nxt
    return guess


def trunc_div(numerator, denominator):
    """Division truncated toward zero; never relies on language floor semantics."""
    if denominator == 0:
        return 0
    negative = (numerator < 0) != (denominator < 0)
    quotient = abs(numerator) // abs(denominator)
    return -quotient if negative else quotient


def paired_series(repo, left, right):
    """Rows carrying both columns, in identifier order."""
    series = []
    for row in repo.rows():
        if row.has(left) and row.has(right):
            series.append((row.value(left), row.value(right)))
    return series


def moments(series):
    """Integer sums needed by the Pearson numerator and denominator."""
    n = len(series)
    sx = sy = sxx = syy = sxy = 0
    for x, y in series:
        sx += x
        sy += y
        sxx += x * x
        syy += y * y
        sxy += x * y
    return n, sx, sy, sxx, syy, sxy


def correlate(repo, left, right):
    """Compute the basis-point coefficient, or raise an ERR code for bad input."""
    if left == right:
        raise LexError("ARG", "same_var")
    if left not in repo.variables():
        raise LexError("NO_VAR", left)
    if right not in repo.variables():
        raise LexError("NO_VAR", right)
    series = paired_series(repo, left, right)
    if len(series) < 2:
        raise LexError("INSUFFICIENT", "pairs")
    n, sx, sy, sxx, syy, sxy = moments(series)
    var_x = n * sxx - sx * sx
    var_y = n * syy - sy * sy
    if var_x <= 0 or var_y <= 0:
        raise LexError("DEGENERATE", "variance")
    root_x = isqrt(var_x)
    root_y = isqrt(var_y)
    if root_x == 0 or root_y == 0:
        raise LexError("DEGENERATE", "variance")
    numerator = n * sxy - sx * sy
    denominator = root_x * root_y
    magnitude_bp = (abs(numerator) * 10000) // denominator
    if magnitude_bp > 10000:
        magnitude_bp = 10000
    r_bp = -magnitude_bp if numerator < 0 else magnitude_bp
    return {
        "a": left,
        "b": right,
        "n": n,
        "r_bp": r_bp,
        "klass": classify(r_bp),
    }


def rank_pairs(repo, k):
    """Enumerate every column pair and keep the strongest k with stable ties."""
    names = repo.variables()
    scored = []
    for i in range(len(names)):
        for j in range(i + 1, len(names)):
            try:
                entry = correlate(repo, names[i], names[j])
            except LexError:
                continue
            if entry is None:
                continue
            entry["mag"] = magnitude(entry["r_bp"])
            scored.append(entry)
    scored.sort(key=lambda e: (-e["mag"], -e["r_bp"], e["a"], e["b"]))
    return scored[:k]
