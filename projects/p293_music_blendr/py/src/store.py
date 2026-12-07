"""Track container, capacity rules and id indexing."""

CAPACITY = 200


class Track(object):
    def __init__(self, track_id, bpm, pitch, gain, dur):
        self.id = track_id
        self.bpm = bpm
        self.pitch = pitch
        self.gain = gain
        self.dur = dur

    def copy(self):
        return Track(self.id, self.bpm, self.pitch, self.gain, self.dur)

    def field(self, name):
        if name == "bpm":
            return self.bpm
        if name == "pitch":
            return self.pitch
        if name == "gain":
            return self.gain
        return self.dur

    def set_field(self, name, value):
        if name == "bpm":
            self.bpm = value
        elif name == "pitch":
            self.pitch = value
        elif name == "gain":
            self.gain = value
        else:
            self.dur = value


class Store(object):
    def __init__(self, capacity=CAPACITY):
        self.capacity = capacity
        self.items = {}

    def size(self):
        return len(self.items)

    def has(self, track_id):
        return track_id in self.items

    def get(self, track_id):
        return self.items.get(track_id)

    def is_full(self):
        return len(self.items) >= self.capacity

    def put(self, track):
        if len(self.items) >= self.capacity and track.id not in self.items:
            return False
        self.items[track.id] = track
        return True

    def remove(self, track_id):
        if track_id not in self.items:
            return None
        return self.items.pop(track_id)

    def ids(self):
        return sorted(self.items.keys())

    def snapshot_ids(self):
        return list(self.items.keys())
