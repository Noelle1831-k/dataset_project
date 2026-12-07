"""Statistical rollups and canonical single-line output formatters."""
from search import trunc_div


def describe(values):
    """Return milli-unit mean/median plus raw extremes for one column."""
    count = len(values)
    total = sum(values)
    ordered = sorted(values)
    mean_mu = trunc_div(total * 1000, count)
    if count % 2 == 1:
        median_mu = ordered[count // 2] * 1000
    else:
        low = ordered[count // 2 - 1]
        high = ordered[count // 2]
        median_mu = trunc_div((low + high) * 1000, 2)
    lowest = ordered[0]
    highest = ordered[count - 1]
    return {
        "n": count,
        "mean_mu": mean_mu,
        "median_mu": median_mu,
        "min": lowest,
        "max": highest,
        "spread": highest - lowest,
    }


def format_correlate(entry):
    """Render the CORRELATE success line."""
    return (
        "OK CORRELATE a={0} b={1} n={2} r_bp={3} dir={4} class={5}".format(
            entry["a"],
            entry["b"],
            entry["n"],
            entry["r_bp"],
            entry["dir"],
            entry["klass"],
        )
    )


def format_report(var, stats):
    """Render the REPORT success line, with every measure already scaled."""
    return (
        "OK REPORT var={0} n={1} mean_mu={2} median_mu={3} "
        "min={4} max={5} spread={6}".format(
            var,
            stats["n"],
            stats["mean_mu"],
            stats["median_mu"],
            stats["min"],
            stats["max"],
            stats["spread"],
        )
    )


def format_pair(position, entry):
    """Render one PAIR leaderboard row."""
    return (
        "PAIR rank={0} a={1} b={2} r_bp={3} n={4} class={5}".format(
            position,
            entry["a"],
            entry["b"],
            entry["r_bp"],
            entry["n"],
            entry["klass"],
        )
    )


def format_error(code):
    """Render the graceful failure line; the process still exits with 0."""
    return "ERR {0}".format(code)
