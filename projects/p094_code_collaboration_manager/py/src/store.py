"""In-memory registries for developers, code files and edit sessions."""

MAX_DEVS = 64
MAX_FILES = 64
MAX_PATCHES = 32
MAX_HISTORY = 256


class Dev:
    __slots__ = ("did", "name", "skill", "commits", "lines_changed")

    def __init__(self, did, name, skill):
        self.did = did
        self.name = name
        self.skill = skill
        self.commits = 0
        self.lines_changed = 0


class CodeFile:
    __slots__ = ("fid", "path", "owner", "lines", "version", "lock", "patches")

    def __init__(self, fid, path, owner, lines):
        self.fid = fid
        self.path = path
        self.owner = owner
        self.lines = lines
        self.version = 1
        self.lock = None
        self.patches = []


class Store:
    def __init__(self):
        self.devs = {}
        self.files = {}
        self.total_commits = 0
        self.history = []

    def dev(self, did):
        return self.devs.get(did)

    def code(self, fid):
        return self.files.get(fid)

    def name_taken(self, name):
        for item in self.devs.values():
            if item.name == name:
                return True
        return False

    def path_taken(self, path):
        for item in self.files.values():
            if item.path == path:
                return True
        return False

    def lock_load(self, did):
        load = 0
        for item in self.files.values():
            if item.lock == did:
                load += 1
        return load

    def total_lines(self):
        total = 0
        for item in self.files.values():
            total += item.lines
        return total

    def total_changed(self):
        total = 0
        for item in self.devs.values():
            total += item.lines_changed
        return total
