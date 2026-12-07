"""Scene container, directed weighted edge index and snapshot primitives."""

EDGE_SEP = "\x1f"


class Scene:
    def __init__(self, sid, domain, title, duration, layers, complexity, tags):
        self.sid = sid
        self.domain = domain
        self.title = title
        self.duration = duration
        self.layers = layers
        self.complexity = complexity
        self.tags = list(tags)
        self.revision = 1

    def copy(self):
        clone = Scene(self.sid, self.domain, self.title, self.duration,
                      self.layers, self.complexity, self.tags)
        clone.revision = self.revision
        return clone


class Store:
    def __init__(self):
        self.scenes = {}
        self.edges = {}

    def has(self, sid):
        return sid in self.scenes

    def get(self, sid):
        return self.scenes.get(sid)

    def put(self, scene):
        self.scenes[scene.sid] = scene

    def remove(self, sid):
        if sid not in self.scenes:
            return False
        del self.scenes[sid]
        dead = []
        for key in self.edges:
            pair = key.split(EDGE_SEP)
            if pair[0] == sid or pair[1] == sid:
                dead.append(key)
        for key in dead:
            del self.edges[key]
        return True

    def edge_key(self, a, b):
        return a + EDGE_SEP + b

    def set_edge(self, a, b, weight):
        self.edges[self.edge_key(a, b)] = weight

    def degree(self, sid):
        total = 0
        for key in self.edges:
            pair = key.split(EDGE_SEP)
            if pair[0] == sid:
                total += self.edges[key]
            elif pair[1] == sid:
                total += self.edges[key]
        return total

    def ids(self):
        return sorted(self.scenes.keys())

    def snapshot(self):
        return {
            "scenes": {key: self.scenes[key].copy() for key in self.scenes},
            "edges": dict(self.edges),
        }

    def restore(self, snap):
        self.scenes = {key: snap["scenes"][key].copy() for key in snap["scenes"]}
        self.edges = dict(snap["edges"])
