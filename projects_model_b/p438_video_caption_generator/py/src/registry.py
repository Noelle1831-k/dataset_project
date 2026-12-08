"""Indexed video repository with aggregate lookup helpers."""
from domain import Video


class VideoRegistry:
    """Owns all registered videos and keeps id lookup constant time."""

    def __init__(self):
        self._by_id = {}
        self.mutations = 0

    def add(self, video):
        if video.vid in self._by_id:
            return "EXISTS"
        self._by_id[video.vid] = video
        self.mutations += 1
        return None

    def get(self, vid):
        return self._by_id.get(vid)

    def require(self, vid):
        video = self._by_id.get(vid)
        return video, (None if video is not None else "NOT_FOUND")

    def remove(self, vid):
        video = self._by_id.pop(vid, None)
        if video is not None:
            self.mutations += 1
        return video

    def videos(self):
        """Return videos in stable identifier order."""
        return [self._by_id[key] for key in sorted(self._by_id)]

    def ids(self):
        return sorted(self._by_id)

    def count(self):
        return len(self._by_id)

    def cue_count(self):
        total = 0
        for video in self._by_id.values():
            total += len(video.cues)
        return total

    def languages(self):
        seen = {}
        for video in self._by_id.values():
            seen[video.lang] = seen.get(video.lang, 0) + 1
        return seen

    def __len__(self):
        return len(self._by_id)
