"""Indexed repository for video entities and aggregate counters."""

from domain import Video


class Registry:
    """Dictionary-backed video store with deterministic snapshot support."""

    def __init__(self):
        self.videos = {}

    def add_video(self, video):
        """Insert a video; duplicate checking belongs to the operation layer."""
        self.videos[video.video_id] = video

    def get_video(self, video_id):
        """Return a video or None without creating a default entry."""
        return self.videos.get(video_id)

    def video_count(self):
        """Return the number of registered videos."""
        return len(self.videos)

    def segment_count(self):
        """Return the total number of candidate segments across all videos."""
        total = 0
        for video in self.videos.values():
            total += video.count()
        return total

    def all_videos(self):
        """Expose a stable iterable of videos for filtering and ranking."""
        return self.videos.values()

    def clone(self):
        """Create an independent copy suitable for journal snapshots."""
        copy = Registry()
        for video in self.videos.values():
            cloned = Video(video_id=video.video_id, duration=video.duration, segments={})
            for segment in video.segments.values():
                cloned.segments[segment.sid] = type(segment)(
                    sid=segment.sid,
                    start=segment.start,
                    end=segment.end,
                    score=segment.score,
                )
            copy.videos[cloned.video_id] = cloned
        return copy
