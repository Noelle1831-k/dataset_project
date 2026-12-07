MAX_HITS = 128
MAX_HISTORY = 128
DEFAULT_BPM = 120
DEFAULT_SWING = 50
DEFAULT_GRID = 4


class BeatState:
    def __init__(self, bpm=DEFAULT_BPM, swing=DEFAULT_SWING, grid=DEFAULT_GRID):
        self.bpm = bpm
        self.swing = swing
        self.grid = grid
        self.hits = {}
        self.history = []


def make_state():
    return BeatState()


def find_hit(state, hit_id):
    return state.hits.get(hit_id)


def put_hit(state, hit):
    if len(state.hits) >= MAX_HITS and hit["id"] not in state.hits:
        return False
    state.hits[hit["id"]] = hit
    return True


def drop_hit(state, hit_id):
    if hit_id not in state.hits:
        return False
    del state.hits[hit_id]
    return True


def all_hits(state):
    return list(state.hits.values())


def distinct_sounds(state):
    return len({hit["sound"] for hit in state.hits.values()})


def distinct_steps(state):
    return len({hit["step"] for hit in state.hits.values()})
