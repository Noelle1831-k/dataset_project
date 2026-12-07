"""Deterministic multi-key video ranking."""

from parser import parse_int
from store import build_scenes

def video_metric(video, metric):
    scenes = build_scenes(video)
    if metric == "scenes":
        return len(scenes)
    if metric == "frames":
        return len(video.frames)
    if metric == "duration":
        return video.duration
    peak = 0
    for scene in scenes:
        if scene.peak_motion > peak:
            peak = scene.peak_motion
    return peak

def handle_top(store, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    limit = parse_int(args[0], 1, 32)
    metric = args[1].lower()
    if metric not in ("scenes", "frames", "duration", "motion"):
        return ["ERR METRIC"]
    if limit is None:
        return ["ERR ARG"]
    rows = []
    for video in store.videos:
        value = video_metric(video, metric)
        rows.append((value, video.ident))
    rows.sort(key=lambda row: (-row[0], row[1]))
    rows = rows[:limit]
    lines = ["RANK " + str(len(rows))]
    for pos, (value, ident) in enumerate(rows):
        lines.append("R " + str(pos + 1) + " " + ident + " " + str(value))
    return lines
