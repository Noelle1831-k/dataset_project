"""Projects, cues, and the in-memory index used by every subsystem."""

MAX_PROJECTS = 32
MAX_CUES = 96
MAX_TRANS = 4
MAX_HISTORY = 6


class Cue:
    def __init__(self, idx, start, end, text):
        self.idx = idx
        self.start = start
        self.end = end
        self.text = text
        self.tr = {}

    def translation(self, lang):
        return self.tr.get(lang)


class Project:
    def __init__(self, pid, src, dst, duration):
        self.pid = pid
        self.src = src
        self.dst = dst
        self.duration = duration
        self.next_idx = 1
        self.cues = []
        self.history = []
        self.by_idx = {}

    def find(self, idx):
        return self.by_idx.get(idx)

    def add_cue(self, start, end, text):
        cue = Cue(self.next_idx, start, end, text)
        self.next_idx += 1
        self.cues.append(cue)
        self.by_idx[cue.idx] = cue
        return cue

    def remove_cue(self, cue):
        self.cues.remove(cue)
        del self.by_idx[cue.idx]

    def export_state(self):
        rows = []
        for cue in self.cues:
            rows.append((cue.idx, cue.start, cue.end, cue.text, dict(cue.tr)))
        return self.next_idx, rows

    def restore_state(self, state):
        next_idx, rows = state
        self.next_idx = next_idx
        self.cues = []
        self.by_idx = {}
        for idx, start, end, text, tr in rows:
            cue = Cue(idx, start, end, text)
            cue.tr = dict(tr)
            self.cues.append(cue)
            self.by_idx[idx] = cue


class Store:
    def __init__(self):
        self.projects = {}

    def get(self, pid):
        return self.projects.get(pid)

    def create(self, pid, src, dst, duration):
        if len(self.projects) >= MAX_PROJECTS:
            return None, "CAPACITY"
        if pid in self.projects:
            return None, "EXISTS"
        project = Project(pid, src, dst, duration)
        self.projects[pid] = project
        return project, None
