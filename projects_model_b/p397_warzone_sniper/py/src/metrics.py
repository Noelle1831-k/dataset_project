"""Integer statistical rollups and canonical output formatters."""

import domain


def render_target_row(prefix, target):
    """Format one target row shared by TARGET and FILTER output."""
    return (
        f"{prefix} id={target.ident} distance={target.distance} "
        f"threat={target.threat} priority={target.priority} armor={target.armor} "
        f"status={domain.target_label(target)} hp={target.hp} "
        f"shots={target.shots} score={target.best}"
    )


def median(values):
    """Return an integer median using floor division for even counts."""
    count = len(values)
    if count == 0:
        return 0
    if count % 2 == 1:
        return values[count // 2]
    return (values[count // 2 - 1] + values[count // 2]) // 2


def percentile(values, percentage):
    """Nearest-rank integer percentile over an ascending value list."""
    if not values:
        return 0
    rank = (percentage * len(values) + 99) // 100
    index = max(0, rank - 1)
    return values[index]


def summarize(repository):
    """Build the STATS line from all registered targets."""
    targets = list(repository.items.values())
    total = len(targets)
    active = sum(1 for target in targets if target.status == domain.ACTIVE)
    if total == 0:
        return (
            "STATS total=0 active=0 mean_distance=0 median_distance=0 "
            "p90_distance=0 mean_threat=0 max_threat=0 outliers=0"
        )
    distances = sorted(target.distance for target in targets)
    threats = [target.threat for target in targets]
    mean_distance = sum(distances) // total
    median_distance = median(distances)
    p90_distance = percentile(distances, 90)
    mean_threat = sum(threats) // total
    max_threat = max(threats)
    outliers = sum(1 for value in distances if value > mean_distance * 2)
    return (
        f"STATS total={total} active={active} mean_distance={mean_distance} "
        f"median_distance={median_distance} p90_distance={p90_distance} "
        f"mean_threat={mean_threat} max_threat={max_threat} outliers={outliers}"
    )
