"""Predicate filtering, deterministic sorting, and top-K selection."""


def camera_matches(camera, zone, status, minrisk):
    """Evaluate all active predicates without side effects."""
    if zone is not None and camera.zone != zone:
        return False
    if status is not None and camera.status != status:
        return False
    return camera.risk() >= minrisk


def sort_key(camera, mode):
    """Return a total-order key with identifier tie-breaking."""
    if mode == "id":
        return (camera.cid,)
    if mode == "events":
        return (-camera.events, camera.cid)
    return (-camera.risk(), camera.cid)


def select_cameras(cameras, zone, status, minrisk, mode, top):
    """Filter, totally order, and truncate the camera collection."""
    chosen = []
    for camera in cameras:
        if camera_matches(camera, zone, status, minrisk):
            chosen.append(camera)
    chosen.sort(key=lambda camera: sort_key(camera, mode))
    if len(chosen) > top:
        return chosen[:top]
    return chosen


def ranking(cameras, limit):
    """Produce a risk leaderboard using the canonical risk ordering."""
    ordered = sorted(cameras, key=lambda camera: sort_key(camera, "risk"))
    return ordered[:limit]
