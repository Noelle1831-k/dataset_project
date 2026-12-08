"""Integer statistics, report rollups, and canonical renderers."""

from domain import ALERT_LEVEL


def mean_score(values):
    """Non-negative floor mean, with zero for an empty sample."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_score(values):
    """Integer median using floor division for even-sized samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_nearest(values, percentile):
    """Nearest-rank percentile with a clamped, integer-only index."""
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percentile * len(ordered) + 99) // 100
    index = rank - 1
    if index < 0:
        index = 0
    if index >= len(ordered):
        index = len(ordered) - 1
    return ordered[index]


def render_camera(camera):
    """Render one filter row with stable key order."""
    return (
        f"CAM id={camera.cid} zone={camera.zone} status={camera.status} "
        f"priority={camera.priority} risk={camera.risk()} "
        f"events={camera.events} alerts={camera.alerts}"
    )


def build_report(registry):
    """Build the aggregate one-line security posture report."""
    cameras = registry.values()
    online, offline, tampered = registry.state_counts()
    values = [camera.risk() for camera in cameras]
    highrisk = 0
    for camera in cameras:
        if camera.risk() >= ALERT_LEVEL:
            highrisk += 1
    return (
        f"REPORT cameras={len(cameras)} online={online} offline={offline} "
        f"tampered={tampered} events={registry.total_events} "
        f"alerts={registry.total_alerts} meanrisk={mean_score(values)} "
        f"medianrisk={median_score(values)} "
        f"p90risk={percentile_nearest(values, 90)} highrisk={highrisk}"
    )
