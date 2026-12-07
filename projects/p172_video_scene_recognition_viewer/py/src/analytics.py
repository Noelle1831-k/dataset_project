"""Integer aggregate statistics and median computation."""

from store import build_scenes

def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2

def collect_scenes(store):
    result = []
    for video in store.videos:
        result.extend(build_scenes(video))
    return result

def all_frames(store):
    result = []
    for video in store.videos:
        result.extend(video.frames)
    return result

def summary_row(label, store, videos):
    frames = []
    scenes = []
    duration = 0
    for video in videos:
        frames.extend(video.frames)
        scenes.extend(build_scenes(video))
        duration += video.duration
    if not frames:
        return None
    bright_total = sum(frame.brightness for frame in frames)
    peak = max(frame.motion for frame in frames)
    spans = [scene.span() for scene in scenes]
    mean_span = sum(spans) // len(spans)
    row = "STATS " + label + " " + str(len(videos)) + " " + str(len(frames))
    row += " " + str(len(scenes)) + " " + str(duration)
    row += " " + str(bright_total // len(frames)) + " " + str(peak)
    row += " " + str(mean_span) + " " + str(median(spans))
    return row

def handle_stats(store, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    if args[0].upper() == "ALL":
        row = summary_row("ALL", store, store.videos)
    else:
        video = store.find_video(args[0])
        if video is None:
            return ["ERR NOTFOUND"]
        row = summary_row(video.ident, store, [video])
    if row is None:
        return ["ERR NOFRAMES"]
    return [row]
