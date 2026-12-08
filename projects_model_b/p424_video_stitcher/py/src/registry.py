"""Indexed in-memory repository for clips and stitch projects."""
from domain import assemble_project
class Repository:
    """Owns all mutable entities and keeps derived projects coherent."""
    def __init__(self):
        self.clips = {}
        self.projects = {}
    def add_clip(self, clip):
        self.clips[clip.id] = clip
    def get_clip(self, cid):
        return self.clips.get(cid)
    def add_project(self, project):
        self.projects[project.id] = project
    def get_project(self, pid):
        return self.projects.get(pid)
    def projects_using(self, cid):
        return [pid for pid, project in self.projects.items() if cid in project.clip_ids]
    def remove_clip(self, cid):
        self.clips.pop(cid, None)
    def rebuild(self, only=None):
        targets = self.projects.items() if only is None else [
            (pid, self.projects[pid]) for pid in only if pid in self.projects]
        for pid, project in targets:
            self.projects[pid] = assemble_project(
                pid, project.clip_ids, project.mode, project.requested, self.clips)
        return len(targets)
    def restore(self, snapshot):
        self.clips = snapshot.clips
        self.projects = snapshot.projects
    def counts(self):
        return len(self.clips), len(self.projects)
