"""In-memory entity containers and indexed lookup helpers."""

MAX_PROJECTS = 64
MAX_CLIPS = 1024
MAX_HISTORY = 4096
MAX_SIDE = 8


def new_project(pid, rows, cols):
    """Build the canonical mutable project record."""
    return {"id": pid, "rows": rows, "cols": cols}


def new_clip(cid, pid, cell, duration_ms, speed_bp):
    """Build the canonical mutable clip record."""
    return {
        "id": cid,
        "project_id": pid,
        "cell": cell,
        "duration_ms": duration_ms,
        "speed_bp": speed_bp,
    }


class Store:
    """All project, clip, and history state for one process."""

    def __init__(self):
        self.projects = {}
        self.clips = {}
        self.history = []

    def project(self, pid):
        """Look up a project or return None."""
        return self.projects.get(pid)

    def clip(self, cid):
        """Look up a clip or return None."""
        return self.clips.get(cid)

    def project_clips(self, pid):
        """Collect the clips belonging to one project."""
        found = []
        for clip in self.clips.values():
            if clip["project_id"] == pid:
                found.append(clip)
        return found

    def cell_owner(self, pid, cell):
        """Find the clip occupying a grid cell, if any."""
        for clip in self.clips.values():
            if clip["project_id"] == pid and clip["cell"] == cell:
                return clip
        return None

    def cell_count(self, project):
        """Return the exact number of grid positions."""
        return project["rows"] * project["cols"]

    def has_project_capacity(self):
        """Check the fixed project allocation bound."""
        return len(self.projects) < MAX_PROJECTS

    def has_clip_capacity(self):
        """Check the fixed clip allocation bound."""
        return len(self.clips) < MAX_CLIPS
