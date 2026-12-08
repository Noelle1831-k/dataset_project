"""Indexed camera repository with rollback-safe snapshots."""

import copy


class Registry:
    """Dictionary-backed camera store plus cumulative event counters."""

    def __init__(self):
        self.cameras = {}
        self.total_events = 0
        self.total_alerts = 0

    def add(self, camera):
        """Insert a camera and return it."""
        self.cameras[camera.cid] = camera
        return camera

    def get(self, cid):
        """Look up a camera by normalized identifier."""
        return self.cameras.get(cid)

    def remove(self, cid):
        """Delete and return a camera, or None when absent."""
        return self.cameras.pop(cid, None)

    def size(self):
        """Return the number of resident cameras."""
        return len(self.cameras)

    def values(self):
        """Return cameras in stable ascending identifier order."""
        return [self.cameras[key] for key in sorted(self.cameras)]

    def state_counts(self):
        """Count camera states without scanning callers."""
        online = 0
        offline = 0
        tampered = 0
        for camera in self.cameras.values():
            if camera.status == "ONLINE":
                online += 1
            elif camera.status == "OFFLINE":
                offline += 1
            else:
                tampered += 1
        return online, offline, tampered

    def snapshot(self):
        """Copy the complete state so a journal entry cannot alias it."""
        return {
            "cameras": copy.deepcopy(self.cameras),
            "total_events": self.total_events,
            "total_alerts": self.total_alerts,
        }

    def restore(self, state):
        """Replace current state with an earlier journal snapshot."""
        self.cameras = copy.deepcopy(state["cameras"])
        self.total_events = state["total_events"]
        self.total_alerts = state["total_alerts"]
