"""Integer pixel metrics, clamping and deterministic aggregation."""

CHECKSUM_MOD = 1000000007


def clamp_pixel(value):
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def trunc_div(value, denom):
    if denom <= 0:
        return 0
    if value >= 0:
        return value // denom
    return -((-value) // denom)


def grid_checksum(grid):
    digest = 0
    for value in grid:
        digest = (digest * 131 + value) % CHECKSUM_MOD
    return digest


def grid_sum(grid):
    total = 0
    for value in grid:
        total += value
    return total


def grid_metrics(grid):
    count = len(grid)
    total = 0
    low = 255
    high = 0
    for value in grid:
        total += value
        if value < low:
            low = value
        if value > high:
            high = value
    if count == 0:
        return {"checksum": 0, "mean": 0, "min": 0, "max": 0, "median": 0}
    ordered = sorted(grid)
    median = ordered[(count - 1) // 2]
    metrics = {
        "checksum": grid_checksum(grid),
        "mean": total // count,
        "min": low,
        "max": high,
        "median": median,
    }
    return metrics


def sum_of_means(state):
    total = 0
    for image in state["images"].values():
        total += grid_metrics(image["grid"])["mean"]
    return total
