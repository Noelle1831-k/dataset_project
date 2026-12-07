"""Filtering, chronological scene listing, and inclusive range scans."""

from parser import parse_int
from store import build_scenes

def scene_value(scene, metric):
    if metric == "brightness":
        return scene.avg_brightness
    if metric == "motion":
        return scene.peak_motion
    if metric == "frames":
        return scene.count
    return scene.span()

def handle_scene(store, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR SYNTAX"]
    video = store.find_video(args[0])
    if video is None:
        return ["ERR NOTFOUND"]
    limit = 256
    if len(args) == 2:
        parsed = parse_int(args[1], 1, 256)
        if parsed is None:
            return ["ERR ARG"]
        limit = parsed
    scenes = build_scenes(video)
    lines = ["COUNT " + str(len(scenes))]
    for i, scene in enumerate(scenes[:limit]):
        row = "SCENE " + video.ident + " " + str(i + 1) + " " + str(scene.start)
        row += " " + str(scene.end) + " " + str(scene.count)
        row += " " + str(scene.avg_brightness) + " " + str(scene.peak_motion)
        row += " " + str(scene.avg_hue)
        lines.append(row)
    return lines

def handle_query(store, args):
    if not args:
        return ["ERR SYNTAX"]
    mode = args[0].upper()
    if mode == "VIDEOS":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        minimum = parse_int(args[1], 0, 256)
        if minimum is None:
            return ["ERR ARG"]
        found = []
        for video in store.videos:
            count = len(build_scenes(video))
            if count >= minimum:
                found.append((video.ident, count, len(video.frames), video.duration))
        found.sort(key=lambda row: row[0])
        lines = ["COUNT " + str(len(found))]
        for ident, scenes, frames, duration in found:
            lines.append("V " + ident + " " + str(scenes) + " " + str(frames) + " " + str(duration))
        return lines
    if mode == "SCENES":
        if len(args) != 4:
            return ["ERR SYNTAX"]
        metric = args[1].lower()
        low = parse_int(args[2], 0, 1000000000)
        high = parse_int(args[3], 0, 1000000000)
        if metric not in ("brightness", "motion", "frames", "span") or low is None:
            return ["ERR METRIC"]
        if high is None or low > high:
            return ["ERR RANGE"]
        rows = []
        for video in store.videos:
            for index, scene in enumerate(build_scenes(video)):
                value = scene_value(scene, metric)
                if value < low or value > high:
                    continue
                rows.append((value, video.ident, index + 1, scene.start, scene.end))
        rows.sort(key=lambda row: (row[0], row[1], row[3]))
        lines = ["COUNT " + str(len(rows))]
        for value, ident, index, start, end in rows:
            row = "Q " + ident + " " + str(index) + " " + str(start)
            row += " " + str(end) + " " + str(value)
            lines.append(row)
        return lines
    return ["ERR ARG"]
