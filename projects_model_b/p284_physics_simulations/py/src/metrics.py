"""Statistical rollups, percentile policy and canonical text formatting."""
def median_value(sorted_values):
    """Return the integer median, flooring an even middle average."""
    size = len(sorted_values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def p90_value(sorted_values):
    """Return nearest-rank percentile 90, using zero for an empty sample."""
    size = len(sorted_values)
    if size == 0:
        return 0
    rank = (9 * size + 9) // 10
    return sorted_values[rank - 1]


def summarize(bodies, steps, time):
    """Build every aggregate needed by a REPORT line."""
    mass_total = 0
    momentum = 0
    energy_total = 0
    energies = []
    for body in bodies:
        mass_total += body.mass
        momentum += body.mass * body.v
        value = body.energy()
        energy_total += value
        energies.append(value)
    energies.sort()
    size = len(energies)
    mean = energy_total // size if size else 0
    outliers = sum(1 for value in energies if value > 2 * mean)
    return {
        "bodies": size, "steps": steps, "time": time,
        "mass": mass_total, "momentum": momentum, "energy": energy_total,
        "mean": mean, "median": median_value(energies),
        "p90": p90_value(energies), "outliers": outliers,
    }


def body_line(body):
    """Render one BODY or ITEM row in stable field order."""
    return ("BODY id=" + body.ident + " mass=" + str(body.mass) +
            " x=" + str(body.x) + " v=" + str(body.v) +
            " q=" + str(body.q) + " ke=" + str(body.energy()))


def item_line(body):
    """Render the compact FILTER row with its own record label."""
    return body_line(body).replace("BODY", "ITEM", 1)


def report_line(stats):
    """Render the complete aggregate REPORT row."""
    keys = ("bodies", "steps", "time", "mass", "momentum", "energy",
            "mean", "median", "p90", "outliers")
    return "REPORT " + " ".join(key + "=" + str(stats[key]) for key in keys)
