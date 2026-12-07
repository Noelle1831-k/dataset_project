"""Aggregate statistics, overlap analysis and SRT/VTT cue formatting."""

import bisect

import parser
import store


def timestamp(ms, comma):
    hours = ms // 3600000
    minutes = (ms % 3600000) // 60000
    seconds = (ms % 60000) // 1000
    frac = ms % 1000
    glue = "," if comma else "."
    return "%02d:%02d:%02d%s%03d" % (hours, minutes, seconds, glue, frac)


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def overlap_pairs(segments):
    starts = [seg.start for seg in segments]
    pairs = 0
    for index, seg in enumerate(segments):
        reach = bisect.bisect_left(starts, seg.end)
        extra = reach - (index + 1)
        if extra > 0:
            pairs += extra
    return pairs


def handle_stats(st, rest):
    parts = rest.split()
    if len(parts) != 1:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    video = store.get_video(st, vid) if vid is not None else None
    if video is None:
        return ["ERR NOVID"]
    segments = store.sorted_segments(video)
    total = 0
    durations = []
    for seg in segments:
        span = seg.end - seg.start
        total += span
        durations.append(span)
    count = len(segments)
    coverage = (total * 10000) // video.duration if video.duration > 0 else 0
    mean = total // count if count > 0 else 0
    median = median_of(durations)
    longest = 0
    best = -1
    for seg in segments:
        span = seg.end - seg.start
        if span > best:
            best = span
            longest = seg.sid
    lines = ["OK STATS count=%d total=%d coverage=%d mean=%d median=%d longest=%d"
             % (count, total, coverage, mean, median, longest)]
    pairs = overlap_pairs(segments)
    if pairs > 0:
        lines.append("OVERLAP %d" % pairs)
    return lines


def handle_export(st, rest):
    parts = rest.split()
    if len(parts) != 2:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    video = store.get_video(st, vid) if vid is not None else None
    if video is None:
        return ["ERR NOVID"]
    fmt = parts[1].lower()
    if fmt not in ("srt", "vtt"):
        return ["ERR FMT"]
    segments = store.sorted_segments(video)
    comma = fmt == "srt"
    lines = ["OK EXPORT %s %d" % (fmt, len(segments))]
    for index, seg in enumerate(segments):
        lines.append("CUE %d %s %s %s" % (index + 1, timestamp(seg.start, comma),
                                          timestamp(seg.end, comma), seg.text))
    return lines
