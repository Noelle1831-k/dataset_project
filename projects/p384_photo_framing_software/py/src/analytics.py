"""Aggregate statistics and report formatting over the frame set."""
import parser as P
import ranking as R


def total_area(frames):
    total = 0
    for frame in frames:
        total += frame.area()
    return total


def mean_area(total, count):
    if count == 0:
        return 0
    return total // count


def median_area(frames):
    if len(frames) == 0:
        return 0
    areas = []
    for frame in frames:
        areas.append(frame.area())
    ordered = R.sort_frames(frames, "area")
    pick = (len(ordered) - 1) // 2
    mid = ordered[pick].area()
    return mid


def max_border(frames):
    best = 0
    for frame in frames:
        if frame.border > best:
            best = frame.border
    return best


def covered_bp(st, frames):
    cap = st.capacity()
    if cap <= 0:
        return 0
    bp = (total_area(frames) * 10000) // cap
    if bp > 10000:
        return 10000
    return bp


def style_breakdown(frames):
    if len(frames) == 0:
        return "-"
    parts = []
    for style in P.STYLES:
        seen = 0
        for frame in frames:
            if frame.style == style:
                seen += 1
        if seen > 0:
            parts.append("%s:%d" % (style, seen))
    return ",".join(parts)


def cmd_stats(st):
    if not st.has_canvas:
        return ("ERR NO_CANVAS", False)
    frames = st.frames
    count = len(frames)
    total = total_area(frames)
    mean = mean_area(total, count)
    median = median_area(frames)
    border = max_border(frames)
    bp = covered_bp(st, frames)
    styles = style_breakdown(frames)
    line = "OK STATS %d %d %d %d %d %d %s" % (
        count, total, bp, mean, median, border, styles
    )
    return (line, True)


def report_line(st):
    count = len(st.frames)
    total = total_area(st.frames)
    return "REPORT %d %d %d" % (count, total, covered_bp(st, st.frames))
