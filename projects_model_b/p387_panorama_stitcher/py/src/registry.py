"""Insertion-ordered entity repository with aggregate counters."""

from domain import Frame, Project, MAX_FRAMES, MAX_PROJECTS


class Registry:
    """Indexed store for frames and panorama plans."""

    def __init__(self):
        self.frames = {}
        self.frame_order = []
        self.projects = {}
        self.project_order = []

    def frame_count(self):
        """Number of retained frames."""
        return len(self.frame_order)

    def project_count(self):
        """Number of retained panorama plans."""
        return len(self.project_order)

    def add_frame(self, frame):
        """Insert a frame, rejecting duplicates and overflow."""
        if frame.fid in self.frames:
            return "EXISTS"
        if len(self.frame_order) >= MAX_FRAMES:
            return "LIMIT"
        self.frames[frame.fid] = frame
        self.frame_order.append(frame.fid)
        return None

    def get_frame(self, fid):
        """Look up a frame or `None`."""
        return self.frames.get(fid)

    def remove_frame(self, fid):
        """Delete a frame while keeping insertion order consistent."""
        if fid not in self.frames:
            return "NOT_FOUND"
        del self.frames[fid]
        self.frame_order = [item for item in self.frame_order if item != fid]
        return None

    def add_project(self, project):
        """Insert a plan, rejecting duplicates and overflow."""
        if project.pid in self.projects:
            return "EXISTS"
        if len(self.project_order) >= MAX_PROJECTS:
            return "LIMIT"
        self.projects[project.pid] = project
        self.project_order.append(project.pid)
        return None

    def get_project(self, pid):
        """Look up a plan or `None`."""
        return self.projects.get(pid)

    def frames_list(self):
        """Frames in registration order."""
        return [self.frames[fid] for fid in self.frame_order]

    def projects_list(self):
        """Plans in creation order."""
        return [self.projects[pid] for pid in self.project_order]

    def snapshot(self):
        """Detached `(frames, projects)` state tuple."""
        frames = [frame.copy() for frame in self.frames_list()]
        projects = [project.copy() for project in self.projects_list()]
        return (frames, projects)

    def restore(self, state):
        """Rebuild indexes from a journal snapshot."""
        frames, projects = state
        self.frames = {}
        self.frame_order = []
        for frame in frames:
            copy = Frame(frame.fid, frame.width, frame.height, frame.exposure,
                         frame.rotation, frame.overlap, frame.tint)
            self.frames[copy.fid] = copy
            self.frame_order.append(copy.fid)
        self.projects = {}
        self.project_order = []
        for project in projects:
            copy = Project(project.pid, project.band, project.mode, project.width,
                           project.height, project.pixels, project.quality,
                           project.grade, project.frame_ids)
            self.projects[copy.pid] = copy
            self.project_order.append(copy.pid)
