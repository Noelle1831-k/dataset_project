"""Core video/frame containers, scene construction, and snapshots."""

MAX_VIDEOS = 32
MAX_FRAMES = 256
MAX_HISTORY = 16
BRIGHT_DELTA = 18
MOTION_SPIKE = 60
HUE_DELTA = 45

class Frame:
    def __init__(self, ts, brightness, motion, hue):
        self.ts = ts
        self.brightness = brightness
        self.motion = motion
        self.hue = hue

    def clone(self):
        return Frame(self.ts, self.brightness, self.motion, self.hue)

class Video:
    def __init__(self, ident, title, duration):
        self.ident = ident
        self.title = title
        self.duration = duration
        self.frames = []

    def clone(self):
        item = Video(self.ident, self.title, self.duration)
        item.frames = [frame.clone() for frame in self.frames]
        return item

class Scene:
    def __init__(self, start, end, count, avg_brightness, peak_motion, avg_hue):
        self.start = start
        self.end = end
        self.count = count
        self.avg_brightness = avg_brightness
        self.peak_motion = peak_motion
        self.avg_hue = avg_hue

    def span(self):
        return self.end - self.start + 1

class Store:
    def __init__(self):
        self.videos = []
        self.history = []

    def find_video(self, ident):
        for video in self.videos:
            if video.ident == ident:
                return video
        return None

    def sorted_frames(self, video):
        return sorted(video.frames, key=lambda frame: frame.ts)

    def find_frame(self, video, ts):
        for frame in video.frames:
            if frame.ts == ts:
                return frame
        return None

    def snapshot(self):
        return [video.clone() for video in self.videos]

    def restore(self, snap):
        self.videos = [video.clone() for video in snap]

def hue_distance(a, b):
    diff = abs(a - b)
    if diff > 180:
        diff = 360 - diff
    return diff

def build_scenes(video):
    frames = sorted(video.frames, key=lambda frame: frame.ts)
    if not frames:
        return []
    starts = []
    for i, frame in enumerate(frames):
        if i == 0:
            starts.append(i)
            continue
        prev = frames[i - 1]
        changed = abs(frame.brightness - prev.brightness) >= BRIGHT_DELTA
        changed = changed or frame.motion >= MOTION_SPIKE
        changed = changed or hue_distance(frame.hue, prev.hue) >= HUE_DELTA
        if changed:
            starts.append(i)
    scenes = []
    for pos, start_idx in enumerate(starts):
        end_idx = starts[pos + 1] - 1 if pos + 1 < len(starts) else len(frames) - 1
        chunk = frames[start_idx:end_idx + 1]
        begin = chunk[0].ts
        finish = video.duration - 1
        if pos + 1 < len(starts):
            finish = frames[starts[pos + 1]].ts - 1
        total_bright = sum(frame.brightness for frame in chunk)
        total_hue = sum(frame.hue for frame in chunk)
        peak = max(frame.motion for frame in chunk)
        scene = Scene(begin, finish, len(chunk), total_bright // len(chunk),
                      peak, total_hue // len(chunk))
        scenes.append(scene)
    return scenes
