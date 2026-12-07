class Store:
    def __init__(self):
        self.clips = {}
        self.history = []

    def count(self):
        return len(self.clips)

    def get(self, clip_id):
        return self.clips.get(clip_id)

    def has(self, clip_id):
        return clip_id in self.clips

    def put(self, clip):
        self.clips[clip["id"]] = clip

    def remove(self, clip_id):
        if clip_id not in self.clips:
            return False
        del self.clips[clip_id]
        return True

    def all_clips(self):
        return list(self.clips.values())

    def clips_in_id_order(self):
        result = []
        for clip_id in sorted(self.clips.keys()):
            result.append(self.clips[clip_id])
        return result

    def live_durations(self):
        values = []
        for clip in self.clips.values():
            values.append(clip["end"] - clip["start"])
        return values

    def history_size(self):
        return len(self.history)
