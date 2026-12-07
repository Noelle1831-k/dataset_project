import query


def scaled_cents(num, den):
    negative = num < 0
    amount = abs(num) * 100 // den
    if negative:
        return -amount
    return amount


def format_cents(cents):
    sign = ""
    if cents < 0:
        sign = "-"
    value = abs(cents)
    return f"{sign}{value // 100}.{value % 100:02d}"


def compute_stats(ds):
    values = sorted(ds.values)
    n = len(values)
    total = 0
    for item in values:
        total += item
    mean_cents = scaled_cents(total, n)
    if n % 2 == 1:
        median_cents = values[n // 2] * 100
    else:
        median_cents = scaled_cents(values[n // 2 - 1] + values[n // 2], 2)
    table, matched = query.freq_table(ds, None, None)
    mode = table[0][0]
    mode_count = 0
    for value, amount in table:
        if amount > mode_count:
            mode = value
            mode_count = amount
    return {
        "n": n,
        "distinct": len(table),
        "min": values[0],
        "max": values[n - 1],
        "sum": total,
        "mean": format_cents(mean_cents),
        "median": format_cents(median_cents),
        "mode": mode,
        "mode_count": mode_count,
    }


def print_stats(ds, name):
    stats = compute_stats(ds)
    line = f"STATS {name} n={stats['n']} distinct={stats['distinct']}"
    line = line + f" min={stats['min']} max={stats['max']} sum={stats['sum']}"
    line = line + f" mean={stats['mean']} median={stats['median']}"
    line = line + f" mode={stats['mode']} mode_count={stats['mode_count']}"
    print(line)
