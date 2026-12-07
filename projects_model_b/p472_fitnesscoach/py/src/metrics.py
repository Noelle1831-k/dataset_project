"""Statistical rollups and canonical REPORT formatting."""
import domain


def mean(total, sessions):
    """Non-negative integer floor mean."""
    return total // sessions if sessions else 0


def median(values):
    """Lower-middle median; even samples floor-average the two middles."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile90(values):
    """Nearest-rank p90 over the retained session sample."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[max(0, index)]


def muscle_text(client):
    """Compact non-zero muscle volume table, `-` when untouched."""
    parts = [f"{muscle}:{client['muscles'][muscle]}"
             for muscle in domain.MUSCLES if client["muscles"][muscle] > 0]
    return ",".join(parts) if parts else "-"


def report(client):
    """Single-line client report with plan coordinates and rollups."""
    sample = client["sessions"]
    plan = f"{client['plan'][0]}x{client['plan'][1]}" if client["plan"] else "-"
    return (f"REPORT user={client['id']} goal={client['goal']} level={client['level']} "
            f"equip={client['equip']} sessions={client['count']} volume={client['total']} "
            f"mean={mean(client['total'], client['count'])} median={median(sample)} "
            f"p90={percentile90(sample)} best={client['best']} "
            f"muscles={muscle_text(client)} plan={plan}")
