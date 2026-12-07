"""Undo history: records inverse operations and replays them."""

MAX_UNDO = 1000


class History:
    """LIFO stack of inverse operations."""

    def __init__(self):
        self.records = []

    def push_remove(self, track_id):
        self.records.append(("remove", track_id))

    def push_restore(self, track):
        self.records.append(("restore", track.copy()))

    def push_tempo(self, tempo):
        self.records.append(("tempo", tempo))

    def size(self):
        return len(self.records)

    def undo(self, steps, store):
        applied = 0
        while applied < steps and self.records:
            kind, payload = self.records.pop()
            if kind == "remove":
                store.remove(payload)
            elif kind == "restore":
                store.put(payload.copy())
            else:
                store.tempo = payload
            applied += 1
        return applied

    def newest_kind(self):
        if not self.records:
            return None
        return self.records[-1][0]
